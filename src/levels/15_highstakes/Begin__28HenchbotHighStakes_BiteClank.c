/* Begin__28HenchbotHighStakes_BiteClank -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the attack on Clank: clears the data of the state and blends to
 * animation 1.
 */

typedef struct Moby Moby;

typedef struct BiteClankData {
    int phase;                      /* 0x00 */
    float turnAngle;                /* 0x04 */
    float turnSpeed;                /* 0x08 */
} BiteClankData;

typedef struct StateMachine {
    char pad_00[0xC];
    BiteClankData *data;            /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct HenchbotHighStakes_BiteClank {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} HenchbotHighStakes_BiteClank;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a,
                                               int b, float start);

void Begin__28HenchbotHighStakes_BiteClank(HenchbotHighStakes_BiteClank *self)
{
    BiteClankData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->phase = 0;
    data->turnAngle = 0.0f;
    data->turnSpeed = 0.0f;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.125f, 0, 1, 0.0f);
}
