/* SentryTurret02_Update__FP4Mobyf -- 144 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the state machine of a sentry turret, counts its age and restores its
 * colour once it no longer flashes.
 */

typedef struct StateMachine StateMachine;

typedef struct State {
    struct State *next;             /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
} State;

/* Temporary data of the idle state. */
typedef struct IdleData {
    unsigned char activated;        /* 0x00 */
} IdleData;

struct StateMachine {
    State *first;                   /* 0x00 */
    State *current;                 /* 0x04 */
    State *previous;                /* 0x08 */
    IdleData *data;                 /* 0x0C */
    struct Moby *moby;              /* 0x10 */
};

typedef struct SentryTurret02Content {
    char pad_00[0x10];
    StateMachine machine;           /* 0x10 */
    State idle;                     /* 0x24 */
    char pad_30[0x34];
    State open;                     /* 0x64 */
} SentryTurret02Content;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    SentryTurret02Content *content; /* 0x58 */
    char pad_5C[0x10];
    unsigned int color;             /* 0x6C */
    float age;                      /* 0x70 */
} Moby;

extern void Update__12StateMachinef(StateMachine *self, float dt);
extern int MobyColor_IsFlashing__FP4Moby(Moby *moby);

void SentryTurret02_Update__FP4Mobyf(Moby *self, float dt)
{
    SentryTurret02Content *content = self->content;
    StateMachine *machine = &content->machine;

    Update__12StateMachinef(machine, dt);
    self->age += 1.0f / 25.0f;
    if (machine->current == &content->idle || machine->current == &content->open)
        self->mode = 0;
    if (!MobyColor_IsFlashing__FP4Moby(self))
        self->color = 0xFFD9D9D9;
}
