/* Alert_CanEnemyPerceiveHero__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_Configb -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the hero is in the open, in line of sight and within the
 * near or the normal range, whatever direction the enemy faces.
 */

typedef struct Moby Moby;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                  /* 0x00 */
    VEC4 up;                     /* 0x10 */
    VEC4 forward;                /* 0x20 */
    VEC4 pos;                    /* 0x30 */
} MATRIX4;

typedef struct Alert_Config {
    float nearCosAngle;          /* 0x00 */
    float nearRange;             /* 0x04 */
    float cosAngle;              /* 0x08 */
    float range;                 /* 0x0C */
    char pad_10[0x0C];
    float eyeOffset;             /* 0x1C */
    float height;                /* 0x20 */
    float touchRadius;           /* 0x24 */
    int (*canSeeHero)();         /* 0x28 */
} Alert_Config;

extern int Alert_IsHeroConcealed__FP4Moby(Moby *alert);
extern int Alert_CheckLOS__FPC7MATRIX4PC4VEC3PC12Alert_Config(const MATRIX4 *eye, const VEC3 *target,
                                                              const Alert_Config *config);

int Alert_CanEnemyPerceiveHero__FP4MobyPC7MATRIX4PC4VEC3PC12Alert_Configb(Moby *alert,
                                                                       const MATRIX4 *eye,
                                                                       const VEC3 *target,
                                                                       const Alert_Config *config,
                                                                       int isNear)
{
    float range = isNear ? config->nearRange : config->range;
    float rangeSq = range * range;
    int result = 0;

    if (!Alert_IsHeroConcealed__FP4Moby(alert) &&
        Alert_CheckLOS__FPC7MATRIX4PC4VEC3PC12Alert_Config(eye, target, config)) {
        float dx = target->x - eye->pos.x;
        float dz = target->z - eye->pos.z;

        if (dx * dx + dz * dz <= rangeSq)
            result = 1;
    }
    return result;
}
