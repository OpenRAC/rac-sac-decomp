/* Arena5SpotlightCtrl_FindTargets__FP4Moby -- 840 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks whether the next enemy of the arena, or the player for an empty slot, stands
 * in the light. If so it raises the alert and turns both sentry turrets on the target
 * with a random projectile and fire mode. Projectiles 0 and 2 have separate branches that
 * play the same sound, as in the retail code.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct EnemySlot {
    struct Moby *moby;              /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct SpotlightCtrlProps {
    void *curve;                    /* 0x00 */
    float speed;                    /* 0x04 */
    struct Moby *enemyList;         /* 0x08 */
    struct Moby *turretA;           /* 0x0C */
    struct Moby *turretB;           /* 0x10 */
} SpotlightCtrlProps;

typedef struct SpotlightCtrlState {
    char pad_00[0x34];
    VEC3 aim;                       /* 0x34 */
    char pad_40[0x14];
    VEC3 target;                    /* 0x54 */
    float tangent;                  /* 0x60 */
    float cosine;                   /* 0x64 */
    char pad_68[0x20];
    unsigned int enemyIndex;        /* 0x88 */
    int delay;                      /* 0x8C */
    int fireModeB;                  /* 0x90 */
    int projectileB;                /* 0x94 */
    int fireModeA;                  /* 0x98 */
    int projectileA;                /* 0x9C */
    unsigned int sound;             /* 0xA0 */
} SpotlightCtrlState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *props;                    /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                     /* 0x260 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const SOUND_ASSET_HANDLE D_L25_003DAEE0;
extern const SOUND_ASSET_HANDLE D_L25_003DAEE8;
extern const SOUND_ASSET_HANDLE D_L25_003DAEF0;

extern float sqrtf(float x);
extern int rand(void);
extern int Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(const VEC3 *origin, const VEC3 *axis, float minCosine, Moby *moby,
                                                    const VEC3 *high, const VEC3 *low, int ignoreEnvironment);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a4, float a5, unsigned char a6, int a7);
extern void Arena3SentryTurret_GetMode__FP4MobyR33Arena3SentryTurret_projectileTypeR27Arena3SentryTurret_fireMode(Moby *turret, int *projectile, int *fireMode);
extern void Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(Moby *turret, int projectile, int fireMode);
extern void Arena3SentryTurret_SetTarget__FP4MobyT0(Moby *turret, Moby *target);
extern void Arena3SentryTurret_TurnOn__FP4Moby(Moby *turret);

#define MODE_ALERT 3
#define NUM_ENEMIES 11

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ EnemySlot *At(EnemySlot *slots, unsigned int index)
{
    return &slots[index];
}

static __inline__ int IsAbove(unsigned int value, unsigned int limit)
{
    return value > limit;
}

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

void Arena5SpotlightCtrl_FindTargets__FP4Moby(Moby *moby)
{
    SpotlightCtrlProps *props = moby->props;
    SpotlightCtrlState *state = moby->state;
    Moby *target;
    VEC3 dir;
    VEC3 low;
    VEC3 high;

    if (props->enemyList == 0) {
        return;
    }
    if (state->delay != 0) {
        state->delay--;
        return;
    }
    target = At(props->enemyList->state, state->enemyIndex)->moby;
    if (target == 0) {
        target = g_pActivePlayer->moby;
    }
    Subtract(&dir, &state->aim, &moby->pos);
    Scale(&dir, &dir, 1.0f / Length(&dir));
    Copy(&low, &target->pos);
    Copy(&high, &low);
    if (Spotlight_Detect__FPC4VEC3T0fP4MobyT0T0b(&moby->pos, &dir, state->cosine, target, &high, &low, 0)) {
        int projectile;
        int fireMode;

        moby->mode = MODE_ALERT;
        Copy(&state->target, &target->pos);
        moby->timer = 250.0f;
        state->delay = 50;
        projectile = RandomFloat() * 4.0f;
        fireMode = RandomFloat() * 3.0f;
        switch (projectile) {
        case 0:
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L25_003DAEE0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        case 1:
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L25_003DAEE8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        case 2:
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L25_003DAEE0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        case 3:
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L25_003DAEF0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            break;
        }
        Arena3SentryTurret_GetMode__FP4MobyR33Arena3SentryTurret_projectileTypeR27Arena3SentryTurret_fireMode(props->turretA, &state->projectileA, &state->fireModeA);
        Arena3SentryTurret_GetMode__FP4MobyR33Arena3SentryTurret_projectileTypeR27Arena3SentryTurret_fireMode(props->turretB, &state->projectileB, &state->fireModeB);
        Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(props->turretA, projectile, fireMode);
        Arena3SentryTurret_SetMode__FP4Moby33Arena3SentryTurret_projectileType27Arena3SentryTurret_fireMode(props->turretB, projectile, fireMode);
        Arena3SentryTurret_SetTarget__FP4MobyT0(props->turretA, target);
        Arena3SentryTurret_SetTarget__FP4MobyT0(props->turretB, target);
        Arena3SentryTurret_TurnOn__FP4Moby(props->turretA);
        Arena3SentryTurret_TurnOn__FP4Moby(props->turretB);
    }
    if (IsAbove(++state->enemyIndex, NUM_ENEMIES)) {
        state->enemyIndex -= NUM_ENEMIES;
    }
}
