/* Update__18BasicActivatedIdlef -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the frozen animation of a waiting enemy run once it is activated.
 */

typedef struct Moby {
    char pad_00[0x64];
    int flags; /* 0x64 */
} Moby;

typedef struct IdleData {
    unsigned char activated; /* 0x00 */
} IdleData;

typedef struct State State;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;         /* 0x04 */
    char pad_08[0x04];
    IdleData *data; /* 0x0C */
    Moby *moby;           /* 0x10 */
} StateMachine;

typedef struct BasicActivatedIdleConfig {
    unsigned int anim;      /* 0x00 */
    unsigned char waitAnim; /* 0x04 */
} BasicActivatedIdleConfig;

typedef struct BasicActivatedIdle {
    char pad_00[0x04];
    StateMachine *machine;                  /* 0x04 */
    char pad_08[0x04];
    const BasicActivatedIdleConfig *config; /* 0x0C */
    State *nextState;                       /* 0x10 */
} BasicActivatedIdle;

void Update__18BasicActivatedIdlef(BasicActivatedIdle *self, float dt)
{
    Moby *moby = self->machine->moby;
    IdleData *data = self->machine->data;

    if (self->config->waitAnim && (moby->flags & 0x800) && data->activated) {
        moby->flags &= ~0x800;
    }
}
