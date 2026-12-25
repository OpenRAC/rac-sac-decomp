/* GCLASER_DoFireDamage__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shoots the laser's damage ray along the moby's forward direction and emits
 * a splash of sparks where it hits something.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
} Moby;

typedef struct Collider Collider;

typedef struct ColliderVtbl {
    int unk_00;
    void (*getVelocity)(VEC3 *out, Collider *self); /* 0x04 */
} ColliderVtbl;

struct Collider {
    const ColliderVtbl *vtbl;   /* 0x00 */
};

typedef struct GCS_HitInfo GCS_HitInfo;
typedef struct GCSWORLD_FindResult GCSWORLD_FindResult;

extern const VEC3 D_L24_002213F4;
extern const GCS_HitInfo D_L24_0025A650;
extern GCSWORLD_FindResult *D_L24_003A31AC;

extern int GCSWORLD_FindInRay__FPC4VEC3T0fii(const VEC3 *start, const VEC3 *dir, float length, int a, int b);
extern Collider *GCSWORLD_CollideBulletRay__FPfP4VEC3T1PC4VEC3T3fPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
    float *t, VEC3 *pos, VEC3 *normal, const VEC3 *start, const VEC3 *dir, float length, const GCS_HitInfo *hit,
    const GCSWORLD_FindResult *found, int count);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(int id, const VEC3 *pos, const VEC3 *velocity,
                                                                              const VEC3 *normal);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ Collider *ShootRay(float *t, VEC3 *pos, VEC3 *normal, const VEC3 *start, const VEC3 *dir, float length,
                                     const GCS_HitInfo *hit)
{
    int count = GCSWORLD_FindInRay__FPC4VEC3T0fii(start, dir, length, 0, 0);

    if (count != 0)
        return GCSWORLD_CollideBulletRay__FPfP4VEC3T1PC4VEC3T3fPC11GCS_HitInfoPC19GCSWORLD_FindResulti(
            t, pos, normal, start, dir, length, hit, D_L24_003A31AC, count);
    return 0;
}

void GCLASER_DoFireDamage__FP4Moby(Moby *moby)
{
    VEC3 start;
    VEC3 dir;
    VEC3 pos;
    VEC3 normal;
    VEC3 velocity;
    float t;
    Collider *collider;

    CopyVec3(&start, &D_L24_002213F4);
    CopyVec3(&dir, &moby->forward);
    collider = ShootRay(&t, &pos, &normal, &start, &dir, 1000000.0f, &D_L24_0025A650);
    if (collider != 0) {
        collider->vtbl->getVelocity(&velocity, collider);
        GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SplashBuiltinIDPC4VEC3N21(0, &pos, &velocity,
                                                                           &normal);
    }
}
