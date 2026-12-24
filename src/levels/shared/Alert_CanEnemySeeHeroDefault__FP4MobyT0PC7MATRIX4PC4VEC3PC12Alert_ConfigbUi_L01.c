/* Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi -- 288 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tests the vision cone, the hiding places and the line of sight. A hero in
 * stealth is only seen by a marked enemy or with flag 4; any other enemy that
 * would have seen him gives stealth completion.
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

typedef struct PLAYER {
    char pad_00[0x268];
    int stealthFlags;            /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int Alert_CheckVisionCone__FPC7MATRIX4PC4VEC3PC12Alert_Configb(const MATRIX4 *eye,
                                                                      const VEC3 *target,
                                                                      const Alert_Config *config,
                                                                      int isNear);
extern int Alert_IsHeroConcealed__FP4Moby(Moby *alert);
extern int Alert_CheckLOS__FPC7MATRIX4PC4VEC3PC12Alert_Config(const MATRIX4 *eye, const VEC3 *target,
                                                              const Alert_Config *config);
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *self);
extern void CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(Moby *enemy, float amount);

static __inline__ int IsInStealth(PLAYER *player)
{
    return (player->stealthFlags >> 1) & 1;
}

int Alert_CanEnemySeeHeroDefault__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigbUi(
    Moby *alert, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    int isNear, unsigned int flags)
{
    int canSee = 0;
    int isMark;
    int inStealth;

    if (Alert_CheckVisionCone__FPC7MATRIX4PC4VEC3PC12Alert_Configb(eye, target, config, isNear) &&
        !Alert_IsHeroConcealed__FP4Moby(alert))
        canSee = Alert_CheckLOS__FPC7MATRIX4PC4VEC3PC12Alert_Config(eye, target, config) != 0;

    isMark = 0;
    if (HoloMonocleMark_AmITheMark__FP4Moby(enemy) || (flags & 4))
        isMark = 1;

    inStealth = IsInStealth(g_pActivePlayer);
    if (canSee && inStealth && !isMark)
        CLANKSTEALTH_GiveStealthCompletion__FP4Mobyf(enemy, 1.0f);

    return canSee && (!inStealth || isMark);
}
