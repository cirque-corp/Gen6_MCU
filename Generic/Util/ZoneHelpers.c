#include "ZoneHelpers.h"
#include "Utils.h"


typedef struct LineSegment_t {
    ContactData_t A;
    ContactData_t B;
} LineSegment_t;

typedef enum PointDirection_t {
    AllPointsAreLinear = 0x0,
    PointsGoingClockwise = 0x1,         // If CW and CCW values are XOR'd, they must equal
    PointsGoingCounterClockwise = 0x2,  // CW_CCW_XOR, which can't be equal to AllPointsAreLinear

    CW_CCW_XOR = PointsGoingClockwise ^ PointsGoingCounterClockwise,
} PointDirection_t;

typedef enum IntersectType_t {
    NoIntersect = 0,
    LinesIntersect,
    PointL1A_IsOnL2,
    PointL1B_IsOnL2,
    PointL2A_IsOnL1,
    PointL2B_IsOnL1,
} IntersectType_t;

/* Helper functions */
static PointDirection_t GetDirectionOfPoints(ContactData_t *p1, ContactData_t *p2, ContactData_t *p3);
static bool IsPointWithinLineBoundaries(ContactData_t *point, LineSegment_t *line);
static IntersectType_t HowDoSegmentsIntersect(LineSegment_t *Line1, LineSegment_t *Line2);
static bool ArePointsEqual(const ContactData_t *A, const ContactData_t *B);

bool ZoneHelper_Rect_IsPointInZone(const RectZone_t *zone, const ContactData_t *point)
{
    if ((point->x >= zone->upperLeftCorner.x) &&
        (point->y >= zone->upperLeftCorner.y) &&
        (point->x <  zone->lowerRightCorner.x) &&
        (point->y <  zone->lowerRightCorner.y))
    {
        return true;
    }
    else
    {
        return false;
    }
}
int32_t ZoneHelper_Rect_IndexOfFirstContainingZone(const RectZone_t *zone, size_t zoneCount, const ContactData_t *point)
{
    int32_t foundIndex = -1;

    for (size_t i = 0; i < zoneCount; ++i)
    {
        if (ZoneHelper_Rect_IsPointInZone(&zone[i], point) == true)
        {
            foundIndex = (int32_t)i;
            break;
        }
    }

    return foundIndex;
}
uint32_t ZoneHelper_Rect_BitmaskOfAllContainingZones(const RectZone_t *zone, size_t zoneCount, const ContactData_t *point)
{
    uint32_t foundMask = 0;

    for (size_t i = 0; i < zoneCount; )
    {
        // Loop to find first containing zone in array. Once found, shorten array to just after
        // that zone index and find the next zone.
        int32_t foundIndex = ZoneHelper_Rect_IndexOfFirstContainingZone(&zone[i], zoneCount - i, point);

        if (foundIndex == -1)
        {
            break;
        }
        else
        {
            // Record bit mask (foundIndex is relative to &zone[i], so we need to add 'i' to it)
            foundMask |= (uint32_t)(1u << (i + (size_t)foundIndex));

            // Advance index to 1 beyond current
            i += (size_t)(foundIndex + 1);
        }
    }

    return foundMask;
}

bool ZoneHelper_Quad_IsPointInZone(const QuadZone_t *zone, const ContactData_t *point)
{
    /* To determine if a point is in the zone, we count the intersections of line segments of
     * the shape and of the point extended to an infinity (In this case, we keep the point's
     * Y-coordinate and set the X-coordinate to zero.)
     * A special case is when the extended line segment passes through a vertex.
     *        ___________________
     *---O   /                   \              - No intersections = Not in zone
     *      /                     \
     *-----/---------O             \            - Odd intersections = In Zone (unless intersection is on vertex)
     *    /                         \
     *---/---------------------------\------O   - Even intersections = Not in zone (unless one is on vertex)
     *  /_____________________________\
     */

    bool result = false;

    LineSegment_t extendedLine = { *point, {0, point->y} };
    size_t intersectionCount = 0;
    size_t segmentTotal = sizeof(zone->corners) / sizeof(zone->corners[0]);
    bool stopCheckingLines = false;

    for (size_t segmentIndex = 0; segmentIndex < segmentTotal; ++segmentIndex)
    {
        LineSegment_t zoneEdge = { zone->corners[segmentIndex], zone->corners[(segmentIndex + 1) % segmentTotal] };

        IntersectType_t type = HowDoSegmentsIntersect(&extendedLine, &zoneEdge);
        switch (type)
        {
        case NoIntersect:
            break;

        case LinesIntersect:
            ++intersectionCount;
            break;

        case PointL1A_IsOnL2:
            // The 'point' is on the zone edge line. Only Some edges are inclusive
            if ((segmentIndex == 0) || (segmentIndex == 3))
            {
                // Check if the point is either of the exclusive points
                // of these lines
                if (((segmentIndex == 0) && ArePointsEqual(point, &zone->corners[1])) ||
                    ((segmentIndex == 3) && ArePointsEqual(point, &zone->corners[3]))
                    )
                {
                    result = false;
                }
                else
                {
                    result = true;
                }
            }
            stopCheckingLines = true;
            break;

        case PointL1B_IsOnL2:
            ++intersectionCount;
        case PointL2A_IsOnL1: break;
        case PointL2B_IsOnL1: break;
            break;
        }

        if (stopCheckingLines) break;
    }

    if (stopCheckingLines == false)
    {
        if ((intersectionCount > 0) && ((intersectionCount & 0x1) == 0x1))
        {
            result = true;
        }
    }


    return result;
}
int32_t ZoneHelper_Quad_IndexOfFirstContainingZone(const QuadZone_t *zone, size_t zoneCount, const ContactData_t *point)
{
    int32_t foundIndex = -1;

    for (size_t i = 0; i < zoneCount; ++i)
    {
        if (ZoneHelper_Quad_IsPointInZone(&zone[i], point) == true)
        {
            foundIndex = (int32_t)i;
            break;
        }
    }

    return foundIndex;
}
uint32_t ZoneHelper_Quad_BitmaskOfAllContainingZones(const QuadZone_t *zone, size_t zoneCount, const ContactData_t *point)
{
    uint32_t foundMask = 0;

    for (size_t i = 0; i < zoneCount; )
    {
        // Loop to find first containing zone in array. Once found, shorten array to just after
        // that zone index and find the next zone.
        int32_t foundIndex = ZoneHelper_Quad_IndexOfFirstContainingZone(&zone[i], zoneCount - i, point);

        if (foundIndex == -1)
        {
            break;
        }
        else
        {
            // Record bit mask (foundIndex is relative to &zone[i], so we need to add 'i' to it)
            foundMask |= (uint32_t)(1u << (i + (size_t)foundIndex));

            // Advance index to 1 beyond current
            i += (size_t)(foundIndex + 1);
        }
    }

    return foundMask;
}

/* Helper functions */
static PointDirection_t GetDirectionOfPoints(ContactData_t *p1, ContactData_t *p2, ContactData_t *p3)
{
    /* By calculating the slopes from p1->p2 and p2->p3, we can determine direction (linear, CW or CCW).
     * Slope is m12 = (y2-y1) / (x2-x1), m23 for the other point set. If m12 is > m23, the points are
     * moving in a CW direction. If m12 < m23, they are moving CCW. If the slopes are equal, they are in
     * a single line (co-linear).
     * To avoid a divide operation, each side is multiplied by both denominators:
     * (y2-y1)/(x2-x1) <=> (y3-y2)/(x3-x2)  -->  (y2-y1)*(x3-x2) <=> (y3-y2)*(x2-x1)
     */
    PointDirection_t result;

    int32_t m12 = ((int32_t)p2->y - (int32_t)p1->y) * ((int32_t)p3->x - (int32_t)p2->x);
    int32_t m23 = ((int32_t)p3->y - (int32_t)p2->y) * ((int32_t)p2->x - (int32_t)p1->x);

    if (m12 < m23)
    {
        result = PointsGoingClockwise;
    }
    else if (m12 > m23)
    {
        result = PointsGoingCounterClockwise;
    }
    else
    {
        result = AllPointsAreLinear;
    }

    return result;
}
static bool IsPointWithinLineBoundaries(ContactData_t *point, LineSegment_t *line)
{
    /* Use RectZone_t as a data structure to represent the bounding box containing 'line'.
     * To do this, we need to establish the upperLeft-most X and Y coordinates, and the
     * lowerRight-most X/Y coordinates. The bounding box will be the same size and shape
     * as if we used the two points inside line, but picking which corners define the
     * box lets us simplify the comparison.
     */
    RectZone_t lineZone;

    if (line->A.x <= line->B.x)
    {
        lineZone.upperLeftCorner.x = line->A.x;
        lineZone.lowerRightCorner.x = line->B.x;
    }
    else
    {
        lineZone.upperLeftCorner.x = line->B.x;
        lineZone.lowerRightCorner.x = line->A.x;
    }

    if (line->A.y <= line->B.y)
    {
        lineZone.upperLeftCorner.y = line->A.y;
        lineZone.lowerRightCorner.y = line->B.y;
    }
    else
    {
        lineZone.upperLeftCorner.y = line->B.y;
        lineZone.lowerRightCorner.y = line->A.y;
    }

    // We could almost use ZoneHelper_Rect_IsPointInZone() for this if
    // it didn't have exclusive edges.
    if ((point->x >= lineZone.upperLeftCorner.x) &&
        (point->y >= lineZone.upperLeftCorner.y) &&
        (point->x <= lineZone.lowerRightCorner.x) &&
        (point->y <= lineZone.lowerRightCorner.y))
    {
        return true;
    }
    else
    {
        return false;
    }
}
static IntersectType_t HowDoSegmentsIntersect(LineSegment_t *Line1, LineSegment_t *Line2)
{
    /* To check if two line segements intersect, we check the direction of their constituent
     * points. (eg Line1.A -> Line1.B -> Line2.A, Line1.A -> Line1.B -> Line2.B and same for Line2)
     * If directions come in CW/CCW pairs, then they intersect.
     *        B         A->B->C is CCW. A->B->D is CW.                 B
     *       /          C->D->A is CW. C->D->B is CCW.                /
     *      /                                                        /
     * C---/------D     For the right example:                      /  C---------D
     *    /             A->B->C is CW. A->B->D is CW.              /
     *   /              C->D->A is CW. C->D->B is CCW.            /
     *  A                                                        A
     *
     * When a point is directly on a line, that is a special case and needs to be detected
     * one-at-a-time.
     */

    IntersectType_t result = NoIntersect;

    PointDirection_t dir1 = GetDirectionOfPoints(&Line2->A, &Line2->B, &Line1->A);
    PointDirection_t dir2 = GetDirectionOfPoints(&Line2->A, &Line2->B, &Line1->B);
    PointDirection_t dir3 = GetDirectionOfPoints(&Line1->A, &Line1->B, &Line2->A);
    PointDirection_t dir4 = GetDirectionOfPoints(&Line1->A, &Line1->B, &Line2->B);

    if (((dir1 ^ dir2) == CW_CCW_XOR) && ((dir3 ^ dir4) == CW_CCW_XOR))
    {
        result = LinesIntersect;
    }
    else if ((dir1 == AllPointsAreLinear) && IsPointWithinLineBoundaries(&Line1->A, Line2))
    {
        result = PointL1A_IsOnL2;   // Line1->A point is on Line2
    }
    else if ((dir2 == AllPointsAreLinear) && IsPointWithinLineBoundaries(&Line1->B, Line2))
    {
        result = PointL1B_IsOnL2;   // Line1->B point is on Line2
    }
    else if ((dir3 == AllPointsAreLinear) && IsPointWithinLineBoundaries(&Line2->A, Line1))
    {
        result = PointL2A_IsOnL1;   // Line2->A point is on Line1
    }
    else if ((dir4 == AllPointsAreLinear) && IsPointWithinLineBoundaries(&Line2->B, Line1))
    {
        result = PointL2B_IsOnL1;   // Line2->B point is on Line1
    }


    return result;
}
static bool ArePointsEqual(const ContactData_t *A, const ContactData_t *B)
{
    uint32_t u32_A = *((uint32_t*)A);
    uint32_t u32_B = *((uint32_t*)B);
    if(u32_A == u32_B)
    //if ((A->x == B->x) && (A->y == B->y))
    {
        return true;
    }
    else
    {
        return false;
    }
}
