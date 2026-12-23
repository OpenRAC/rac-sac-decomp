/* Begin__15AlertSuspicious -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the suspicious state: plays the walk animation, picks a place to
 * look at and starts with the first step.
 */

struct Moby;

/* What the state keeps between two frames. */
typedef struct SuspiciousMemory {
    unsigned char step;                     /* 0x00 */
} SuspiciousMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    SuspiciousMemory *memory;               /* 0x0C */
    struct Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct SuspiciousParams {
    char pad_00[8];
    unsigned int walkAnim;                  /* 0x08 */
} SuspiciousParams;

typedef struct AlertSuspicious {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const SuspiciousParams *params;         /* 0x0C */
} AlertSuspicious;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float time, int restart, int loop, float start);
extern void SetTargetPos__15AlertSuspicious(AlertSuspicious *self);

void Begin__15AlertSuspicious(AlertSuspicious *self)
{
    SuspiciousMemory *memory = self->machine->memory;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->params->walkAnim, 0.125f, 0, 1, 0.0f);
    SetTargetPos__15AlertSuspicious(self);
    memory->step = 0;
}
