/* Arena4_HeatAndDamageArena__FP4Moby -- 604 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Warms the arena up or lets it cool towards its limit, tints the player and the
 * enemies with the heat, lights the arena, and burns the player when it is hot.
 */

struct Moby;
struct PLAYER;
struct MobyFlameConfig;
struct MobyFlameEffect;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EnemySlot {
    struct Moby *moby;                      /* 0x00 */
    char pad_04[0x1C];
} EnemySlot;

typedef struct WaveState {
    EnemySlot enemies[12];                  /* 0x00 */
} WaveState;

typedef struct ControllerParams {
    char pad_00[0x68];
    struct Moby *wave;                      /* 0x68 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;               /* 0x54 */
    struct WaveState *state;                /* 0x58 */
    char pad_5C[8];
    unsigned int flags;                     /* 0x64 */
    char pad_68[4];
    unsigned int color;                     /* 0x6C */
} Moby;

typedef struct PLAYER {
    char pad_00[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x10];
    float health;                           /* 0x274 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float D_L21_0028D190;
extern float D_L21_0028D194;
extern float D_L21_0028D198;
extern const VEC3 D_L21_002CC298;
extern const struct MobyFlameConfig D_L21_002CC368;
extern const struct MobyFlameEffect G_mobyFlameDefaultEffect;

extern void LIGHT_DynamicPointLight__FPC4VEC3Uif(const VEC3 *pos, unsigned int color,
    float radius);
extern void MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
    Moby *moby, const struct MobyFlameConfig *config, float time, unsigned int id,
    PLAYER *player, int strength, int b, const struct MobyFlameEffect *effect, const VEC3 *pos);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);

static __inline__ const float *ClampRef(const float *v, const float *lo, const float *hi)
{
    if (*v < *lo) {
        return lo;
    }
    if (*hi < *v) {
        return hi;
    }
    return v;
}

static __inline__ void Clamp(float *v, float lo, float hi)
{
    *v = *ClampRef(v, &lo, &hi);
}

int Arena4_HeatAndDamageArena__FP4Moby(Moby *moby)
{
    ControllerParams *params = moby->params;
    float amount;
    unsigned int color;
    int level;
    int i;

    if (D_L21_0028D194 > D_L21_0028D190) {
        D_L21_0028D190 += 0.2f * (1.0f / 50.0f);
    } else {
        D_L21_0028D190 -= 4.0f * (1.0f / 50.0f);
    }
    Clamp(&D_L21_0028D190, 0.0f, 2.0f);
    if (D_L21_0028D190 == 0.0f) {
        D_L21_0028D194 = 2.0f;
    }

    amount = D_L21_0028D190 * 0.5f;
    level = (int)((1.0f - amount) * 255.0f);
    color = 0xFFFFFFFF;
    color = (color & 0xFFFF00FF) | (level << 8);
    color = (color & 0xFF00FFFF) | (level << 16);
    g_pActivePlayer->moby->color = color;
    for (i = 0; i < 12; i++) {
        Moby *enemy = params->wave->state->enemies[i].moby;

        if (enemy != 0 && !(enemy->flags & 8)) {
            enemy->color = color;
        }
    }
    LIGHT_DynamicPointLight__FPC4VEC3Uif(&D_L21_002CC298, color, amount * 80.0f + 20.0f);

    if (D_L21_0028D190 > 1.0f) {
        PLAYER *player;

        MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(
            g_pActivePlayer->moby, &D_L21_002CC368, 0.0f, 0, 0, 0, 1,
            &G_mobyFlameDefaultEffect, 0);
        player = g_pActivePlayer;
        player->health -= D_L21_0028D190 * D_L21_0028D198 * (1.0f / 25.0f);
        if (player->health <= 0.0f) {
            player->health = 0.0f;
        }
        GLOBALVARS_ResetBoltMultiplier__Fv();
    }
    return 0;
}
