/*
This was produced from crt0s.S by running the gcc preprocessor with the needed defines:
"%ESIRISC_DIR%gnu\bin\esirisc-elf-gcc.exe" -E -P -o crt0s_preprocessed.S -D__update_addr_enabled__ -D__branch_zero_enabled__ -D__stop_enabled__ -D__von_neumann__ -D__registers__=16 -D__vregisters__=0 -D__load_multiple_enabled__ -D__bits__=32 -D__vbits__=0 -D__interrupts__=17 crt0s.S

Commenting out the vector table was done after running the gcc command.
*/

/* Exclude interrupt vectors and use those in Bootloader
        .section .vector, "a", @progbits
_reset_vector: .address _reset_handler
_unrecoverable_vector: .address _unrecoverable_handler
_hardwarefailure_vector: .address _hardwarefailure_handler
_runtime_vector: .address _runtime_handler
_memory_vector: .address _memory_handler
_systemcall_vector: .address _systemcall_handler
_debug_vector: .address _debug_handler
_nmi_vector: .address _nmi_handler
_interrupt0_vector: .address _interrupt0_handler
_interrupt1_vector: .address _interrupt1_handler
_interrupt2_vector: .address _interrupt2_handler
_interrupt3_vector: .address _interrupt3_handler
_interrupt4_vector: .address _interrupt4_handler
_interrupt5_vector: .address _interrupt5_handler
_interrupt6_vector: .address _interrupt6_handler
_interrupt7_vector: .address _interrupt7_handler
_interrupt8_vector: .address _interrupt8_handler
_interrupt9_vector: .address _interrupt9_handler
_interrupt10_vector: .address _interrupt10_handler
_interrupt11_vector: .address _interrupt11_handler
_interrupt12_vector: .address _interrupt12_handler
_interrupt13_vector: .address _interrupt13_handler
_interrupt14_vector: .address _interrupt14_handler
_interrupt15_vector: .address _interrupt15_handler
_interrupt16_vector: .address _interrupt16_handler
*/
        .section .boot, "ax", @progbits
        .weak _GLOBAL_OFFSET_TABLE_
        .global _start
        .global _default_reset_handler
        .type _default_reset_handler, @function
        .align 4
_start:
_default_reset_handler:
        rcsr arg0, Thread, TC
        or arg0, 0xf802
        wcsr Thread, TC, arg0
.Linit_regs:
        l sp, _fstack
        l gp, _GLOBAL_OFFSET_TABLE_
        l arg0, _fdata
        l arg1, _fdata_rom
        cmp arg0, arg1
        be .Ldone_data_relocation
        l arg2, _edata
        sub arg2, arg0
        call memcpy
.Ldone_data_relocation:
        l arg0, _main
        b arg0
        .section .text
        .weak esi_timer_auto_init_sys_timer
        .type _main, @function
_main:
        l arg0, _fbss
        l arg1, 0
        l arg2, _ebss
        sub arg2, arg0
        call __esirisc_memsetv_8baligned
        l arg0, esi_timer_auto_init_sys_timer
        bz arg0, .Lcall_main
        call arg0
.Lcall_main:
        l arg0, 0
        l arg1, 0
        call main
.Lstop_after_main:
        stop
        .global _default_unrecoverable_handler
        .type _default_unrecoverable_handler, @function
        .global _default_unhandled_handler
        .type _default_unhandled_handler, @function
        .align 4
_default_unrecoverable_handler:
_default_unhandled_handler:
.Lstop_due_to_exception:
        stop
