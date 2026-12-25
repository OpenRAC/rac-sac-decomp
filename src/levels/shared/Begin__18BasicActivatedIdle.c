/* Begin__18BasicActivatedIdle -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the idle: an enemy that waits is frozen at the start of its
 * animation, any other blends it in. It is not activated yet.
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

extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__18BasicActivatedIdle(BasicActivatedIdle *self)
{
    Moby *moby = self->machine->moby;
    IdleData *data = self->machine->data;

    if (self->config->waitAnim) {
        MOBY_SnapMobyAnim__FP4MobyUif(moby, self->config->anim, 0.0f);
        moby->flags |= 0x800;
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, self->config->anim, 0.125f, 0, 1, 0.0f);
    }
    data->activated = 0;
}
