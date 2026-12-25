/* OnRespawn__12BalconyDeathP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the respawned enemy its full health for the current level.
 * When the class of the enemy lacks the flag 0x4000, the state pointer stays null
 * and the health is still written through it, as in the original.
 */

typedef struct EnemyState {
    float health; /* 0x00 */
} EnemyState;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags; /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    MobyClass *info;    /* 0x10 */
    char pad_14[0x1C];
    unsigned int id;    /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    char pad_44[0x14];
    EnemyState *state;  /* 0x58 */
} Moby;

typedef struct BalconyDeath BalconyDeath;

extern int G_levelId;
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int type, unsigned int level, int replay);

static __inline__ EnemyState *GetEnemyState(Moby *moby)
{
    EnemyState *state = 0;

    if (moby->type->info->flags & 0x4000) {
        state = moby->state;
    }
    return state;
}

static __inline__ float GetLevelHealth(unsigned int type, const int *level)
{
    return ENEMYSTATS_GetHealth__FUiUib(type, *level, GLOBALVARS_IsInReplayMode__Fv());
}

void OnRespawn__12BalconyDeathP4Moby(BalconyDeath *self, Moby *moby)
{
    EnemyState *state = GetEnemyState(moby);

    state->health = GetLevelHealth(moby->type->id, &G_levelId);
}
