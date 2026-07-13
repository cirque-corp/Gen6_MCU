
#include "ContactModifyUtil.h"


void ContactMod_PreProcess(ContactMod_t *ctx, Contacts_t *contacts)
{
    // Clear any contact slots that need to lift-off this round.
    if (ctx->liftoffMask != 0)
    {
        contacts->contactValidMask &= ~ctx->liftoffMask;
        contacts->largeContactMask &= ~ctx->liftoffMask;
        ctx->liftoffMask = 0;
    }
}

void ContactMod_ExtendAndPalmLiftoffContact(ContactMod_t *ctx, Contacts_t *contacts, size_t index)
{
    contacts->contactValidMask |= (1 << index);
    contacts->largeContactMask |= (1 << index);
    ctx->liftoffMask |= (1 << index); // Record this contact so it will be lifted off next time.
}
