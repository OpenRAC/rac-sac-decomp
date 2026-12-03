/* Assign the geometry definition's retained skeleton reference. */

struct ApeSkeletonDef;
struct ApeGeomDef {
    unsigned char prefix[0x9C];
    struct ApeSkeletonDef *skeleton;
};

extern struct ApeSkeletonDef **__as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(
    struct ApeSkeletonDef **reference, struct ApeSkeletonDef *skeleton);

struct ApeSkeletonDef **SetSkeleton__10ApeGeomDefP14ApeSkeletonDef(
    struct ApeGeomDef *geometry, struct ApeSkeletonDef *skeleton)
{
    return __as__t10ApeTRefPtr1Z14ApeSkeletonDefP14ApeSkeletonDef(&geometry->skeleton, skeleton);
}
