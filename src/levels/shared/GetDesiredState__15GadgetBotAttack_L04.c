/* GetDesiredState__15GadgetBotAttack -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in the attack until its animation is over (for the player's bot, far
 * enough along), then sets the delay before the next attack, shakes the
 * controller when rumble is on and goes to the machine's default state.
 */

typedef struct State State;
typedef struct Moby Moby;
typedef struct ApeInputDeviceBase ApeInputDeviceBase;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GadgetBotAttack {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
    int unk_08;                     /* 0x08 */
    float delay;                    /* 0x0C */
} GadgetBotAttack;

typedef struct GlobalVars {
    char pad_00[0x44];
    int rumble;                     /* 0x44 */
} GlobalVars;

extern Moby *D_L04_00289A14;
extern GlobalVars *pGV;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern ApeInputDeviceBase *CONTROLLER_GetApeInputDevice__Fv(void);
extern void SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(ApeInputDeviceBase *self, int motor, float rate, float time);
extern State *GetDesiredStateDefault__12StateMachine(StateMachine *self);

State *GetDesiredState__15GadgetBotAttack(GadgetBotAttack *self)
{
    Moby *moby = self->machine->moby;
    float delay = 0.5f;
    int done;

    if (moby == D_L04_00289A14) {
        done = MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.53333336f;
        delay = 0.1f;
    } else {
        done = MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1);
    }
    if (done) {
        if (pGV->rumble && CONTROLLER_GetApeInputDevice__Fv())
            SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(CONTROLLER_GetApeInputDevice__Fv(), 0, 1.0f, 0.25f);
        self->delay = delay;
        return GetDesiredStateDefault__12StateMachine(self->machine);
    }
    return (State *)self;
}
