/* Test containment against the region's embedded box. */

struct ApePVSRegion;
struct ApeAABox;
struct ApeSphere;

extern int Contains__C8ApeAABoxRC9ApeSphere(const struct ApeAABox *box, const struct ApeSphere *object);

int Contains__C12ApePVSRegionRC9ApeSphere(const struct ApePVSRegion *region, const struct ApeSphere *object)
{
    const struct ApeAABox *box = (const struct ApeAABox *)((const unsigned char *)region + 0x10);

    return Contains__C8ApeAABoxRC9ApeSphere(box, object);
}
