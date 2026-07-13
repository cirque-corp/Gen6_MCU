
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __EXRTACTION_TO_CONTACTS_H__
/** @cond GUARD_MACRO */
#define __EXRTACTION_TO_CONTACTS_H__ /**< Guard macro */
/** @endcond */

/**
 * @fn void LegacyXYFToContacts(LegacyXYF_t* xyfData, Contacts_t* contactData);
 *
 * @brief convert LegacyXYF position data to Contacts_t data
 *
 * @param [in,out] xyfData	   If non-null, information describing the xyf data.
 * @param [in,out] contactData If non-null, information describing the Contacts_t data.
 */
void LegacyXYFToContacts(LegacyXYF_t* xyfData, Contacts_t* contactData);

#endif //__EXRTACTION_TO_CONTACTS_H__

#ifdef __cplusplus
}
#endif
