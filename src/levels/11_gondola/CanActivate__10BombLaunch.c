/* CanActivate__10BombLaunch -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allows the bomb launch while the player's distance lies within the configured
 * range, widened by the configured margin.
 */

typedef struct AnimSub {
    char pad_00[0x10];
    float speed;                    /* 0x10 */
} AnimSub;

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct JackState {
    int unk_00;
} JackState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x46 - 0x3C];
    unsigned char phase;            /* 0x46 */
    AnimSub *sub;                   /* 0x48 */
    char pad_4C[0x58 - 0x4C];
    JackState *state;               /* 0x58 */
    char pad_5C[0x70 - 0x5C];
    float timer;                    /* 0x70 */
} Moby;

typedef struct StateContext {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct BombLaunch {
    int unk_00;
    StateContext *context;          /* 0x04 */
} BombLaunch;

typedef struct BombAttackConfig {
    float minRange;                 /* 0x00 */
    float maxRange;                 /* 0x04 */
    float margin;                   /* 0x08 */
} BombAttackConfig;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int targetId;          /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern BombAttackConfig *JackShared_GetBombAttackConfig__Fv(void);
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int target, const VEC3 *pos);

static __inline__ float Square(float x)
{
    return x * x;
}

int CanActivate__10BombLaunch(BombLaunch *self)
{
    float distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(g_pActivePlayer->targetId, &self->context->moby->pos);
    BombAttackConfig *config = JackShared_GetBombAttackConfig__Fv();

    return distSq > Square(config->minRange - config->margin)
        && distSq < Square(config->maxRange + config->margin);
}
