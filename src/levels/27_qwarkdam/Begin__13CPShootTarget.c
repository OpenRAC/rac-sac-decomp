/* Begin__13CPShootTarget -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the standing animation, both timers and the shot data afresh.
 */

typedef struct Moby Moby;

/* What the behaviour remembers while it is active. */
typedef struct ShootData {
    unsigned char unk_00;           /* 0x00 */
    unsigned char unk_01;           /* 0x01 */
} ShootData;

typedef struct StateMachine {
    char pad_00[0xC];
    ShootData *transient;           /* 0x0C */
    Moby *owner;                    /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    const void *vtable;             /* 0x08 */
    float timer;                    /* 0x0C */
    float activeTime;               /* 0x10 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b,
    float start);

void Begin__13CPShootTarget(State *self)
{
    ShootData *data = self->machine->transient;
    Moby *moby = self->machine->owner;

    self->activeTime = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    data->unk_01 = 0;
    self->timer = 0.0f;
    data->unk_00 = 0;
}
