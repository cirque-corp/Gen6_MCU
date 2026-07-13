/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __CONTACT_MODIFY_UTIL_H__
/** @cond GUARD_MACRO */
#define __CONTACT_MODIFY_UTIL_H__ /**< Guard macro */
/** @endcond */

#include <stddef.h>
#include "ContactAndGestureData.h"

    /** State data needed by ContactMod helper functions */
    typedef struct ContactMod_t
    {
        uint8_t liftoffMask;    /**< A mask of contacts that must be lifted off next iteration */
    } ContactMod_t;


    /** Modify and record any contact data before other uses. This must be called before using
        the contacts structure in any code.
        @param ctx A pointer to the active ContactMod_t state data
        @param contacts A pointer to the contacts structure to use
        */
    void ContactMod_PreProcess(ContactMod_t *ctx, Contacts_t *contacts);


    /** Extend a recent liftoff contact by one more frame in order to make it non-confident
        @param ctx A pointer to the active ContactMod_t state data
        @param contacts A pointer to the contacts structure to modify.
        @param index The index of the contact to extend and palm
        */
    void ContactMod_ExtendAndPalmLiftoffContact(ContactMod_t *ctx, Contacts_t *contacts, size_t index);


    /** Artificially lift-off a single contact
        @param contacts A pointer to the contacts structure to modify.
        @param index The index of the contact to force a lift-off
        */
    static inline void ContactMod_ArtificialLiftoffContact(Contacts_t *contacts, size_t index)
    {
        contacts->contactValidMask &= ~(1 << index);
        contacts->artificialLiftoffMask |= (1 << index);
    }

    /** Artificially lift-off a mask of contacts
        @param contacts A pointer to the contacts structure to modify.
        @param mask The bit-mask of contacts to force a lift-off
        */
    static inline void ContactMod_ArtificialLiftoffContact_Mask(Contacts_t *contacts, size_t mask)
    {
        contacts->contactValidMask &= ~mask;
        contacts->artificialLiftoffMask |= mask;
    }


    /** Palm the specified contact
        @param contacts A pointer to the contacts structure to modify.
        @param index The index of the contact to palm
        */
    static inline void ContactMod_PalmContact(Contacts_t *contacts, size_t index)
    {
        contacts->largeContactMask |= 1 << index;
    }

    /** Palm the specified mask of contacts
        @param contacts A pointer to the contacts structure to modify.
        @param mask A bitmask of contacts that should be palm'd
        */
    static inline void ContactMod_PalmContact_Mask(Contacts_t *contacts, uint8_t mask)
    {
        contacts->largeContactMask |= mask;
    }

#endif //__CONTACT_MODIFY_UTIL_H__

#ifdef __cplusplus
}
#endif
