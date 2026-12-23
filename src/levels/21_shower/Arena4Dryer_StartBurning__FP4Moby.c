/* Arena4Dryer_StartBurning__FP4Moby -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets every enemy caught by the dryer on fire.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct Tie {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Tie;

typedef struct DryerParams {
    Moby *bolt;                 /* 0x00 */
    Tie *tie;                   /* 0x04 */
    void *unk_08;               /* 0x08 */
} DryerParams;

typedef struct DryerState {
    VEC3 home;                  /* 0x00 */
    float height;               /* 0x0C */
    Moby *enemies[48];          /* 0x10 */
    unsigned int enemyCount;    /* 0xD0 */
    int unk_D4;                 /* 0xD4 */
    int unk_D8;                 /* 0xD8 */
    unsigned int burnSound;     /* 0xDC */
    unsigned char deactivated;  /* 0xE0 */
} DryerState;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    DryerParams *params;        /* 0x54 */
    DryerState *state;          /* 0x58 */
};

struct PLAYER;
struct MobyFlameConfig;
struct MobyFlameEffect;

extern const struct MobyFlameConfig D_L21_002CC3F0;
extern const struct MobyFlameEffect G_mobyFlameDefaultEffect;
extern int MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(Moby *moby, const struct MobyFlameConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, int force, const struct MobyFlameEffect *effect, const VEC3 *offset);

void Arena4Dryer_StartBurning__FP4Moby(Moby *self)
{
    DryerState *state = self->state;
    unsigned int i;

    for (i = 0; i < state->enemyCount; i++)
        MobyFlame_Spawn__FP4MobyPC15MobyFlameConfigfUiP6PLAYER18MobyDamageStrengthbPC15MobyFlameEffectPC4VEC3(state->enemies[i], &D_L21_002CC3F0, 0.0f, 0, 0, 0, 1, &G_mobyFlameDefaultEffect, 0);
}
