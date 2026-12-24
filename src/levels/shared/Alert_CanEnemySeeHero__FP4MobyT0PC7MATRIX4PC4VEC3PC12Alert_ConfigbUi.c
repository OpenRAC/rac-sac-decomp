/* Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks the configuration's own test whether the enemy sees the hero, or the
 * default test when it has none. Flag 8 turns sight off.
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
    int (*canSeeHero)(struct Moby *alert, struct Moby *enemy, const MATRIX4 *eye,
                      const VEC3 *target, const struct Alert_Config *config,
                      int isNear, unsigned int flags); /* 0x28 */
} Alert_Config;

extern int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    int isNear, unsigned int flags);

int Alert_CanEnemySeeHero__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    int isNear, unsigned int flags)
{
    if (flags & 8)
        return 0;
    if (config->canSeeHero != 0)
        return config->canSeeHero(alert, enemy, eye, target, config, isNear, flags);
    return Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
        alert, enemy, eye, target, config, isNear, flags);
}
