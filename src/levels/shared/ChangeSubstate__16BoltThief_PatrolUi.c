/* ChangeSubstate__16BoltThief_PatrolUi -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the patrol between walking, started at a random point of the walk
 * animation, and pausing.
 */

typedef struct Moby Moby;

typedef struct PatrolData {
    char pad_00[0x14];
    unsigned int substate;            /* +0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    PatrolData *data;                 /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_Patrol {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
} BoltThief_Patrol;

extern int rand(void);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const Moby *moby, unsigned int anim);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float time);

void ChangeSubstate__16BoltThief_PatrolUi(BoltThief_Patrol *self, unsigned int substate)
{
    Moby *moby = self->machine->moby;
    PatrolData *data = self->machine->data;

    switch (substate) {
    case 0:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.125f, 0, 1,
            MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, 3) * (rand() * (1.0f / 2147483648.0f)));
        break;
    case 1:
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 7, 0.125f, 0, 1, 0.0f);
        break;
    }
    data->substate = substate;
}
