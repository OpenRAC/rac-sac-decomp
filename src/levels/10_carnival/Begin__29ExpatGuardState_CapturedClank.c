/* Begin__29ExpatGuardState_CapturedClank -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts one of the guard's two idle animations, chosen at random.
 */

typedef struct GuardData {
    char pad_00[0x20];
    unsigned int anim;              /* 0x20 */
} GuardData;

typedef struct Moby {
    char pad_00[0x58];
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct ExpatGuardState_CapturedClank {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} ExpatGuardState_CapturedClank;

extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);

void Begin__29ExpatGuardState_CapturedClank(ExpatGuardState_CapturedClank *self)
{
    Moby *moby = self->machine->moby;
    GuardData *data = moby->data;

    data->anim = (rand() & 1) ? 2 : 0x11;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, data->anim, 0.1f, 0, 1, 0.0f);
}
