/* GiantQwarkBlaster_MegaBlasterExpand__FP4Moby -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the expanded phase of the mega blaster and targets the nearest moby
 * around the muzzle.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    char pad_40[0x5];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct MobyCollResult {
    Moby *moby;                 /* 0x00 */
    char pad_04[0x1C];
} MobyCollResult;

typedef struct GiantQwarkBlaster {
    char pad_00[0x30];
    Moby *target;               /* 0x30 */
} GiantQwarkBlaster;

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_SetMeshGroupVisibility__FP4MobyUcb(Moby *moby, unsigned int group, int enabled);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const void *m, const VEC3 *v);
extern int MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
    MobyCollResult *results, int max, const VEC3 *center, float radius, int mask, int a, int b,
    int category);

extern const VEC3 D_L05_00238630;       /* muzzle offset */

void GiantQwarkBlaster_MegaBlasterExpand__FP4Moby(Moby *moby)
{
    GiantQwarkBlaster *self = moby->state;
    VEC3 muzzle;
    MobyCollResult result;

    MOBY_SnapMobyAnim__FP4MobyUif(moby, 3, 0.0f);
    moby->phase = 1;
    MOBY_SetMeshGroupVisibility__FP4MobyUcb(moby, 1, 1);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, moby, &D_L05_00238630);
    if (MOBYCOLL_FindMobysInSphereSorted__FP14MobyCollResultiPC4VEC3fiii25MobyFormCollisionCategory(
            &result, 4, &muzzle, 300.0f, 0x29, 1, 2, 1)) {
        self->target = result.moby;
    }
}
