#include "ShutdownControl.h"
#include "ProjectConfig.h"
#include <stdint.h>
#include <stdbool.h>
#if (REAL_HW == 1)
#include <esirisc/interrupt.h>
#else
// Host build: forward declarations only — implementations provided by
// the test infrastructure or a virtual platform stub.
extern void     esi_interrupt_set_mask(uint32_t mask);
extern uint32_t esi_interrupt_get_mask(void);
#endif
#include "MeasEngine_Olympus.h"
#include "AfePwrMgmt_Olympus.h"
#include "olympus_1p2.h"

static volatile bool shutdownIrqPending;
static bool shtdHigh;

void ShutdownControl_Init(void)
{
    uint32_t ldoReg;

    // Sample SHTD at boot and keep the PM bits asserted until we explicitly hand off.
    shutdownIrqPending = false;
    ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);
    shtdHigh = ((ldoReg & A_SYS_LDO__SHTD_REQ) != 0u);
    ldoReg |= (A_SYS_LDO__SHTD_REQ_IRQ | A_SYS_LDO__SHTD_REQ_IRQ_EN |
               A_SYS_LDO__PORA_EN | A_SYS_LDO__LDO15_EN | A_SYS_LDO__BG_POR15_EN);
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);
}

void ShutdownControl_Process(void)
{
    uint32_t ldoReg;
    bool currentShtdHigh;

    if (!shutdownIrqPending)
    {
        return;
    }
    shutdownIrqPending = false;

    ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);
    currentShtdHigh = ((ldoReg & A_SYS_LDO__SHTD_REQ) != 0u);

    // SHTD is active HIGH. A falling edge means the request released before we
    // committed to the PM handoff — re-arm for the next edge and keep running.
    if (!currentShtdHigh)
    {
        shtdHigh = false;
        ldoReg |= A_SYS_LDO__SHTD_REQ_IRQ | A_SYS_LDO__SHTD_REQ_IRQ_EN;
        OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);
        // Re-enable the vector at the CPU controller level for the next edge.
        esi_interrupt_set_mask(esi_interrupt_get_mask() | (1u << VectorNumber_Vshutdown));
        return;
    }
    ShutdownControl_Shutdown();
}

void ShutdownControl_Shutdown(void)
{
    uint32_t ldoReg;

    shtdHigh = true;
    ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);

    // Clear any latched SHTD interrupt flag so it cannot confuse later bring-up.
    ldoReg |= A_SYS_LDO__SHTD_REQ_IRQ;
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);

    // Put electrodes to ground. Flash-resident call; must complete before BG
    // is disabled (RST_33 falls when BG_POR15_EN is cleared, taking flash offline).
    MeasEngine_Olympus_SetupElectrodesForIdle();

    // Power down the AFE cleanly. Flash-resident call; same constraint as above.
    AfePwrMgmt_SetPower_Olympus(NULL, AfePwrMgmtStatus_LowPower);

    // --- From here, execution is from RAM (.quick_ram). ---

    ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);

    // Step 1: Mask POR15M_B reset so that disabling the bandgap does not
    //         trigger an immediate reset before PM logic takes control.
    //         NOTE: POR15_MASK_EN is marked "DFT testing only" in the memory
    //         map, but bench testing confirms it is REQUIRED for correct
    //         operation — removing it prevents shutdown entirely (contacts
    //         keep tracking). The analog PM cannot latch without it.
    ldoReg |= A_SYS_LDO__POR15_MASK_EN;
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);

    // Step 2: Disable bandgap, LDO15, and PORA. After this write RST_33
    //         will fall and flash is no longer accessible.
    ldoReg &= ~(A_SYS_LDO__BG_POR15_EN |
                A_SYS_LDO__LDO15_EN |
                A_SYS_LDO__PORA_EN);
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);

    // Brief delay for PM propagation (HW team recommendation).
    for (volatile int i = 0; i < 64; i++) { }

    // Step 3: Unmask POR15M_B. Analog PM now holds the device in shutdown
    //         until SHTD releases, at which point the HW resets the device.
    ldoReg &= ~A_SYS_LDO__POR15_MASK_EN;
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);

#if (REAL_HW == 1)
    // Wait for hardware reset. If the PM handoff latched correctly the chip
    // resets before this loop exits. If SHTD releases early or the handoff
    // failed, force a firmware reset so the system can recover on reboot.
    volatile uint32_t timeout = 32000u;  // ~10 ms at 37.5 MHz (75 MHz OSC / CPUCLK_CFG=2)
    while (timeout > 0u)
    {
        ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);
        if (!(ldoReg & A_SYS_LDO__SHTD_REQ))
        {
            break;  // SHTD released before HW reset fired; fall through to FW_RST.
        }
        timeout--;
    }
    _SysController.FW_RST = A_SYS_FW_RST__FW_RST_COOKIE;
    while (1) { }  // Wait for reset to take effect.
#endif
}

#if (SHTD_FEATURE_ENABLE == 1)
#if (REAL_HW == 1)
void __attribute__((interrupt, noinline)) ShutdownIsr(void)
#else
void ShutdownIsr(void)
#endif
{
    // The eSi-RISC CPU interrupt controller re-latches this vector before the
    // peripheral register writes below propagate past reti. Masking at the CPU
    // controller level here is the only reliable way to prevent re-entry storm.
    // Process re-enables the vector after handling each edge.
    esi_interrupt_set_mask(esi_interrupt_get_mask() & ~(1u << VectorNumber_Vshutdown));

    uint32_t ldoReg = OLY_REG_READ(_SysController.LDO, A_SYS_LDO);
    // ASIC team: SHTD_REQ_IRQ_EN must be cleared in the ISR so the interrupt
    // does not fire again immediately on return.
    ldoReg &= ~A_SYS_LDO__SHTD_REQ_IRQ_EN;
    // ASIC team: SHTD_REQ_IRQ must have a 1 written to it in the ISR to clear
    // the interrupt flag (W1C — write 1 to clear).
    ldoReg |= A_SYS_LDO__SHTD_REQ_IRQ;
    OLY_REG_WRITE(_SysController.LDO, A_SYS_LDO, ldoReg);

    shutdownIrqPending = true;
}

#if (SECURE_BL_MODE == 1)
// In secure builds the vector table uses statically-named functions.
// Provide the required name as a thin wrapper so SHTD works in secure projects.
#if (REAL_HW == 1)
void __attribute__((interrupt, noinline)) __shtd_interrupt(void)
#else
void __shtd_interrupt(void)
#endif
{
    ShutdownIsr();
}
#endif

#endif
