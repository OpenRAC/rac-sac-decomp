/* Begin__5Punch -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the animation of the punch at its configured speed and looks for the
 * target it should hit.
 */

typedef struct MobyAnim {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} MobyAnim;

typedef struct Moby {
    char pad_00[0x48];
    MobyAnim *anim;                         /* 0x48 */
} Moby;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
    char pad_264[0x158];
    int punchAnim;                          /* 0x3BC */
} PLAYER;

/* The settings of a punch start with those of its target search. */
typedef struct PunchConfig {
    char target[0x58];                      /* 0x00 */
    int anim;                               /* 0x58 */
    char pad_5C[4];
    float startTime;                        /* 0x60 */
    float speed;                            /* 0x64 */
} PunchConfig;

typedef struct PunchData {
    Moby *target;                           /* 0x00 */
    char pad_04[0x20];
    int unk_24;                             /* 0x24 */
    unsigned char unk_28;                   /* 0x28 */
} PunchData;

typedef struct StateMachine {
    char pad_00[0x0C];
    PunchData *data;                        /* 0x0C */
    PLAYER *player;                         /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const PunchConfig *config;              /* 0x0C */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern Moby *Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(PLAYER *player, const void *config);

void Begin__5Punch(State *self)
{
    PLAYER *player = self->machine->player;
    PunchData *data;

    player->punchAnim = self->config->anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(player->moby, player->punchAnim, 0.15f, 0, 1, self->config->startTime);
    player->moby->anim->speed = self->config->speed;
    data = self->machine->data;
    data->unk_24 = 0;
    data->unk_28 = 0;
    data->target = Punch_FindBestTarget__FP6PLAYERPCQ211PunchConfig12TargetConfig(player, self->config->target);
}
