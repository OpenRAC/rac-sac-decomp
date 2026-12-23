/* Begin__24AmoeboidSmall_Suspicious -- 96 bytes.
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
    unsigned int walkAnim;                  /* 0x00 */
} SuspiciousParams;

typedef struct AmoeboidSmall_Suspicious {
    int field_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const SuspiciousParams *params;         /* 0x0C */
} AmoeboidSmall_Suspicious;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(struct Moby *moby, unsigned int anim, float time, int restart, int loop, float start);
extern void SetTargetPos__24AmoeboidSmall_Suspicious(AmoeboidSmall_Suspicious *self);

void Begin__24AmoeboidSmall_Suspicious(AmoeboidSmall_Suspicious *self)
{
    SuspiciousMemory *memory = self->machine->memory;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, self->params->walkAnim, 0.125f, 0, 1, 0.0f);
    SetTargetPos__24AmoeboidSmall_Suspicious(self);
    memory->step = 0;
}
