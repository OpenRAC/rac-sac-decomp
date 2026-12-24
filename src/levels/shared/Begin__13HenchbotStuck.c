/* Begin__13HenchbotStuck -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the stuck state: requests to stay in it and blends to
 * animation 1.
 */

typedef struct Moby Moby;

typedef struct StateData {
    void *nextState;                        /* 0x00 */
} StateData;

typedef struct StateMachine {
    char pad_00[0xC];
    StateData *data;                        /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotStuck {
    char pad_00[4];
    StateMachine *machine;                  /* 0x04 */
} HenchbotStuck;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void Begin__13HenchbotStuck(HenchbotStuck *self)
{
    StateData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->nextState = self;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.15f, 0, 1, 0.0f);
}
