/* Test containment against the region's embedded box. */

struct ApePVSRegion;
struct ApeAABox;
struct AVec3;

extern int Contains__C8ApeAABoxRC5AVec3(const struct ApeAABox *box, const struct AVec3 *object);

int Contains__C12ApePVSRegionRC5AVec3(const struct ApePVSRegion *region, const struct AVec3 *object)
{
    const struct ApeAABox *box = (const struct ApeAABox *)((const unsigned char *)region + 0x10);

    return Contains__C8ApeAABoxRC5AVec3(box, object);
}
