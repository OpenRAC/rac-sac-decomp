/* Level08SuperMidgeHappyFunTimeController_Update__FP4Mobyf -- 464 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Runs the midge arena: alerts the enemies while the player is inside, shows a
 * help text when the player leaves, and opens the next hatch each time few enough
 * enemies are left. After the last hatch the controller is destroyed.
 *
 * The retail code converts the unsigned enemy count to float for the test against
 * zero; the conversion is kept.
 */

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

struct Trigger;
struct Moby;

/* One enemy the spawner has out. */
typedef struct SpawnSlot {
    struct Moby *moby;          /* 0x00 */
    char pad_04[0x1C];
} SpawnSlot;

typedef struct SpawnerState {
    SpawnSlot slots[12];        /* 0x00 */
} SpawnerState;

typedef struct Params {
    struct Trigger *trigger;    /* 0x00 */
    struct Moby *alert;         /* 0x04 */
    struct Moby *spawner;       /* 0x08 */
    struct Moby *hatches[13];   /* 0x0C */
} Params;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    unsigned char phase;        /* 0x46 */
    char pad_47[0xD];
    Params *params;             /* 0x54 */
    SpawnerState *state;        /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const VEC3 *point);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void Level08Hatch_Explode__FP4Moby(Moby *hatch);

#define HELP_COMEBACK (-0xC1)

static __inline__ unsigned int CountSpawned(const Moby *spawner)
{
    SpawnerState *state = spawner->state;
    unsigned int count = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (state->slots[i].moby != 0) {
            count++;
        }
    }
    return count;
}

void Level08SuperMidgeHappyFunTimeController_Update__FP4Mobyf(Moby *self, float dt)
{
    Params *params = self->params;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
        Alert_SetAlerted__FP4MobyPC4VEC3(params->alert, &g_pActivePlayer->pos);
        self->phase = 1;
    }
    if (!HUDHELP_WasShown__Fi(HELP_COMEBACK) && self->phase == 1 &&
        !TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
        HUDHELP_showHelp__FPCciUibT3("ht_midge_arena_comeback", HELP_COMEBACK, 0xFFFFFFFF, 1, 0);
    }
    if (self->mode == 12) {
        if ((float)CountSpawned(params->spawner) <= 0.0f) {
            Level08Hatch_Explode__FP4Moby(params->hatches[self->mode++]);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
    } else if (CountSpawned(params->spawner) < 6) {
        Level08Hatch_Explode__FP4Moby(params->hatches[self->mode++]);
    }
}
