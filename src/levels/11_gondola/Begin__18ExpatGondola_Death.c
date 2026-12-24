/* Begin__18ExpatGondola_Death -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death: remembers the height, takes the enemy out of its
 * controller's list and starts the falling animation.
 * Flag 8 of the enemy is set twice when it leaves the list, as in the original.
 */

typedef struct Moby Moby;

typedef struct EnemySlot {
    char pad_00[0x1A];
    unsigned short active : 1;      /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct ControllerState {
    EnemySlot slots[12];            /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount;      /* 0x194 */
} ControllerState;

typedef struct ExpatGondolaContent {
    char pad_00[0x24];
    Moby *controller;               /* 0x24 */
    char pad_28[0x64];
    int enemySlot;                  /* 0x8C */
} ExpatGondolaContent;

struct Moby {
    char pad_00[0x34];
    float height;                   /* 0x34 */
    char pad_38[0x20];
    void *state;                    /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

typedef struct DeathData {
    float height;                   /* 0x00 */
} DeathData;

typedef struct StateMachine {
    char pad_00[0xC];
    DeathData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_Death {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
    int unk_08;
    unsigned char exploding;        /* 0x0C */
} ExpatGondola_Death;

extern void *memset(void *dst, int value, unsigned int size);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

static __inline__ void RemoveEnemy(Moby *controller, int index)
{
    ControllerState *state = controller->state;
    EnemySlot *slot = &state->slots[index];

    if (slot->active)
        state->activeCount--;
    memset(slot, 0, sizeof(EnemySlot));
}

void Begin__18ExpatGondola_Death(ExpatGondola_Death *self)
{
    Moby *moby = self->machine->moby;
    DeathData *data = self->machine->data;
    ExpatGondolaContent *content = moby->state;

    self->exploding = 1;
    data->height = moby->height;
    if (content->enemySlot != 0xFF) {
        RemoveEnemy(content->controller, content->enemySlot);
        content->enemySlot = 0xFF;
        moby->flags &= ~0x10;
        moby->flags |= 8;
    }
    moby->flags |= 8;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x16, 0.12f, 0, 1, 0.0f);
}
