/* Test containment against the region's embedded box. */

struct ApePVSRegion;
struct ApeAABox;

extern int Contains__C8ApeAABoxRC8ApeAABox(const struct ApeAABox *box, const struct ApeAABox *object);

int Contains__C12ApePVSRegionRC8ApeAABox(const struct ApePVSRegion *region, const struct ApeAABox *object)
{
    const struct ApeAABox *box = (const struct ApeAABox *)((const unsigned char *)region + 0x10);

    return Contains__C8ApeAABoxRC8ApeAABox(box, object);
}
