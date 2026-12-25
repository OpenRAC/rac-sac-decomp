/* KickOut__9GBP_Wheel -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the walk out of the wheel when the player's bot is in it. The start
 * time of the animation is read back from the field that was just cleared.
 */

typedef struct Moby Moby;

typedef struct WheelData {
    char pad_00[0x28];
    float time;                 /* 0x28 */
    int phase;                  /* 0x2C */
} WheelData;

typedef struct StateMachine {
    char pad_00[0xC];
    WheelData *data;            /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
} State;

extern Moby *D_L04_00289A14;

extern int GadgetBot_IsPlayerInWheel__Fv(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void KickOut__9GBP_Wheel(State *self)
{
    WheelData *data = self->machine->data;

    if (GadgetBot_IsPlayerInWheel__Fv() && D_L04_00289A14 == self->machine->moby) {
        data->time = 0.0f;
        data->phase = 2;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 0x12, 0.125f, 0, 1, data->time);
    }
}
