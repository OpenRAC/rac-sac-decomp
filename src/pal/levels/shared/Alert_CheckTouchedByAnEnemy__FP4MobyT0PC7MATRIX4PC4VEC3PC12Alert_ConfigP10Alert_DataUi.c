/* Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi -- 300 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts how long the hero has stood within touching distance of the enemy;
 * returns 1 after a third of a second. Stealth protects from unmarked enemies.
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

typedef struct Alert_Data {
    int timer;                   /* 0x00 */
    float touchTime;             /* 0x04 */
    float targetX;               /* 0x08 */
    float targetZ;               /* 0x0C */
    int level;                   /* 0x10 */
} Alert_Data;

typedef struct PLAYER {
    char pad_00[0x268];
    int stealthFlags;            /* 0x268 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int HoloMonocleMark_AmITheMark__FP4Moby(Moby *self);

static __inline__ int IsInStealth(PLAYER *player)
{
    return (player->stealthFlags >> 1) & 1;
}

static __inline__ int IsTouching(const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config)
{
    float dx = target->x - eye->pos.x;
    float dz = target->z - eye->pos.z;
    float radius = config->touchRadius + 0.25f;

    if (dx * dx + dz * dz <= radius * radius &&
        __builtin_fabsf(target->y - eye->pos.y) <= config->height)
        return 1;
    return 0;
}

int Alert_CheckTouchedByAnEnemy__FP4MobyT0PC7MATRIX4PC4VEC3PC12Alert_ConfigP10Alert_DataUi(
    Moby *alert, Moby *enemy, const MATRIX4 *eye, const VEC3 *target, const Alert_Config *config,
    Alert_Data *data, unsigned int flags)
{
    if (flags & 0x20)
        return 0;
    if (IsInStealth(g_pActivePlayer) && !HoloMonocleMark_AmITheMark__FP4Moby(enemy))
        return 0;

    if (IsTouching(eye, target, config)) {
        data->touchTime += 1.0f / 25.0f;
        if (data->touchTime >= 0.33333f)
            return 1;
    } else {
        data->touchTime = 0.0f;
    }
    return 0;
}
