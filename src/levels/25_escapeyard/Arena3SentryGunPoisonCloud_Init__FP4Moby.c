/* Arena3SentryGunPoisonCloud_Init__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the poison hazard up for the active player, with the damage of this level.
 */

typedef struct PoisonCloudState {
    char pad_00[0xC];
    float smokeTime;                /* 0x0C */
} PoisonCloudState;

typedef struct Moby {
    char pad_00[0x58];
    PoisonCloudState *state;        /* 0x58 */
} Moby;

typedef struct PLAYER PLAYER;

typedef struct PoisonHazard {
    int unk_00;                     /* 0x00 */
    float damage;                   /* 0x04 */
    int unk_08;                     /* 0x08 */
    int unk_0C;                     /* 0x0C */
    PLAYER *player;                 /* 0x10 */
} PoisonHazard;

extern int G_levelId;
extern PLAYER *g_pActivePlayer;
extern PoisonHazard D_L25_00299708;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);

int Arena3SentryGunPoisonCloud_Init__FP4Moby(Moby *self)
{
    PoisonCloudState *state = self->state;

    D_L25_00299708.damage = ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(0, G_levelId,
        GLOBALVARS_IsInReplayMode__Fv());
    D_L25_00299708.player = g_pActivePlayer;
    D_L25_00299708.unk_08 = 0;
    D_L25_00299708.unk_0C = 0;
    state->smokeTime = 0.0f;
    return 1;
}
