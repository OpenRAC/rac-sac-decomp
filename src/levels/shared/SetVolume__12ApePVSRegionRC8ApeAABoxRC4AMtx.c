/* Transform the source box into the region's embedded volume. */

struct ApePVSRegion;
struct ApeAABox;
struct AMtx;

extern void Transform__8ApeAABoxRC8ApeAABoxRC4AMtx(
    struct ApeAABox *output, const struct ApeAABox *source, const struct AMtx *transform);

void SetVolume__12ApePVSRegionRC8ApeAABoxRC4AMtx(
    struct ApePVSRegion *region, const struct ApeAABox *source, const struct AMtx *transform)
{
    struct ApeAABox *volume = (struct ApeAABox *)((unsigned char *)region + 0x10);

    Transform__8ApeAABoxRC8ApeAABoxRC4AMtx(volume, source, transform);
}
