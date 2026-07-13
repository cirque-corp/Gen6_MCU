/** @file */ 
 
#ifdef __cplusplus
extern "C" {
#endif

#ifndef __ZONE_HELPERS_H__
/** @cond GUARD_MACRO */
#define __ZONE_HELPERS_H__ /**< Guard macro */
/** @endcond */

#include <stdbool.h>
#include <stddef.h>
#include "ContactAndGestureData.h"

    /** Definition of a rectangular zone. Points assume upper left to be the (0,0) origin */
    typedef struct RectZone_t
    {
        ContactData_t upperLeftCorner;  /**< Upper-left corner of zone area */
        ContactData_t lowerRightCorner; /**< Lower-right corner of zone area */
    } RectZone_t;

    /** Definition of a quadrilateral zone. Points assume upper left to be the (0,0) origin */
    typedef struct QuadZone_t
    {
        ContactData_t corners[4];   /**< Corner points starting with Upper-left and going clockwise */
    } QuadZone_t;



    /** Determine if a point is within the given zone.
     *  @param zone A pointer to a zone
     *  @param point A pointer to a point
     *  @return True if point is within zone, otherwise False
     */
    bool ZoneHelper_Rect_IsPointInZone(const RectZone_t *zone, const ContactData_t *point);

    /** Determine first zone in a list that a given point resides within
     *  @param zone A pointer to an array of zones
     *  @param zoneCount The number of elements in zone array
     *  @param point A pointer to a point
     *  @return Index of first zone in list that contains point, otherwise -1 if point isn't in any zone.
     */
    int32_t ZoneHelper_Rect_IndexOfFirstContainingZone(const RectZone_t *zone, size_t zoneCount, const ContactData_t *point);

    /** Get bitmask of all zones a point is within, up to a zoneCount of 32
     *  @param zone A pointer to an array of zones
     *  @param zoneCount The number of elements in zone array
     *  @param point A pointer to a point
     *  @return A set bit for each index that point is within, zero if point is in none.
     */
    uint32_t ZoneHelper_Rect_BitmaskOfAllContainingZones(const RectZone_t *zone, size_t zoneCount, const ContactData_t *point);


    /** Determine if a point is within the given zone.
     *  @param zone A pointer to a zone
     *  @param point A pointer to a point
     *  @return True if point is within zone, otherwise False
     */
    bool ZoneHelper_Quad_IsPointInZone(const QuadZone_t *zone, const ContactData_t *point);

    /** Determine first zone in a list that a given point resides within
     *  @param zone A pointer to an array of zones
     *  @param zoneCount The number of elements in zone array
     *  @param point A pointer to a point
     *  @return Index of first zone in list that contains point, otherwise -1 if point isn't in any zone.
     */
    int32_t ZoneHelper_Quad_IndexOfFirstContainingZone(const QuadZone_t *zone, size_t zoneCount, const ContactData_t *point);

    /** Get bitmask of all zones a point is within, up to a zoneCount of 32
     *  @param zone A pointer to an array of zones
     *  @param zoneCount The number of elements in zone array
     *  @param point A pointer to a point
     *  @return A set bit for each index that point is within, zero if point is in none.
     */
    uint32_t ZoneHelper_Quad_BitmaskOfAllContainingZones(const QuadZone_t *zone, size_t zoneCount, const ContactData_t *point);

#endif //__ZONE_HELPERS_H__


#ifdef __cplusplus
}
#endif
