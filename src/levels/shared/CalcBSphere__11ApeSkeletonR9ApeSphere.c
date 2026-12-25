/* CalcBSphere__11ApeSkeletonR9ApeSphere -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the sphere around the skeleton's bounding box and keeps a copy of
 * it in the skeleton. The box is set to zero first, although CalcBBox resets it.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));


typedef struct ApeAABox {
    u128 min;                       /* 0x00 */
    u128 max;                       /* 0x10 */
} ApeAABox;

typedef struct ApeSphere {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float radius;                   /* 0x0C */
} ApeSphere;

typedef struct ApeSkeleton {
    char pad_00[0x10];
    ApeSphere sphere;               /* 0x10 */
} ApeSkeleton;

extern const u128 _10AVec3Const$ZERO;
extern void Sync__11ApeSkeleton(ApeSkeleton *self);
extern void CalcBBox__11ApeSkeletonR8ApeAABox(ApeSkeleton *self, ApeAABox *box);
extern void Set__9ApeSphereRC8ApeAABox(ApeSphere *self, const ApeAABox *box);

static __inline__ void CopySphere(ApeSphere *out, const ApeSphere *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->radius = in->radius;
}

void CalcBSphere__11ApeSkeletonR9ApeSphere(ApeSkeleton *self, ApeSphere *sphere)
{
    ApeAABox box;

    Sync__11ApeSkeleton(self);
    box.max = box.min = _10AVec3Const$ZERO;
    CalcBBox__11ApeSkeletonR8ApeAABox(self, &box);
    Set__9ApeSphereRC8ApeAABox(sphere, &box);
    CopySphere(&self->sphere, sphere);
}
