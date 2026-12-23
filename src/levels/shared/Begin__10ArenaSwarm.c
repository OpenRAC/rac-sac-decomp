/* Begin__10ArenaSwarm -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the swarm behaviour: makes the enemy chase if it does not yet, clears the
 * behaviour data and blends to the first animation.
 */

typedef struct AnimData AnimData;

typedef struct Controller {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[0x4];
} Controller;

typedef struct Moby {
    char pad_00[0x58];
    Controller *state;              /* 0x58 */
} Moby;

typedef struct AnimTime {
    int unk_00;
    float blend;                    /* 0x04 */
} AnimTime;

typedef struct SwarmData {
    int unk_00;
    int unk_04;
    AnimTime time;                  /* 0x08 */
    const AnimData *anim;           /* 0x10 */
    int unk_14;
} SwarmData;

typedef struct StateMachine {
    char pad_00[0xC];
    SwarmData *data;                /* 0x0C */
} StateMachine;

typedef struct SwarmConfig {
    const AnimData *anim;           /* 0x00 */
} SwarmConfig;

typedef struct ArenaSwarm {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x8];
    const SwarmConfig *config;      /* 0x10 */
    int unk_14;
    Moby *moby;                     /* 0x18 */
    unsigned int index;             /* 0x1C */
} ArenaSwarm;

extern void EnemyController_StartChase__FP4MobyUi(Moby *moby, unsigned int index);
extern void BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(ArenaSwarm *self, const AnimData *anim, int restart, int loop, float time);

static __inline__ Controller *GetController(Moby *moby, unsigned int index)
{
    return &moby->state[index];
}

static __inline__ float GetBlend(const AnimTime *time)
{
    return time->blend;
}

static __inline__ void Reset(AnimTime *time)
{
    time->unk_00 = 0;
    time->blend = 0.0f;
}

void Begin__10ArenaSwarm(ArenaSwarm *self)
{
    SwarmData *data = self->machine->data;

    if (!(GetController(self->moby, self->index)->flags & 1)) {
        EnemyController_StartChase__FP4MobyUi(self->moby, self->index);
    }
    data->unk_14 = 0;
    data->unk_04 = 0;
    data->unk_00 = 0;
    data->anim = self->config->anim;
    Reset(&data->time);
    BlendAnim__13ArenaBehaviorPC8AnimDatabT2f(self, data->anim, 0, 1, GetBlend(&data->time));
}
