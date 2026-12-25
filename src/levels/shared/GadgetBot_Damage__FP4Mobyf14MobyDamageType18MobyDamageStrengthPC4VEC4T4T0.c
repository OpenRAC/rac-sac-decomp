/* GadgetBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hands damage to the state machine of a bot. When the bot that the player
 * controls takes it, the controller also rumbles if vibration is on. Always
 * returns 0. The result for the other bots is dropped.
 */

typedef struct VEC4 VEC4;
typedef struct ApeInputDeviceBase ApeInputDeviceBase;

typedef struct GadgetBotStateMachine {
    char pad_00[0x14];
} GadgetBotStateMachine;

typedef struct GadgetBotState {
    char pad_00[0x24];
    GadgetBotStateMachine machine; /* 0x24 */
    GadgetBotStateMachine playerMachine; /* 0x38 */
} GadgetBotState;

typedef struct Moby {
    char pad_00[0x58];
    GadgetBotState *state; /* 0x58 */
} Moby;

typedef struct GlobalVars {
    char pad_00[0x44];
    int vibration; /* 0x44 */
} GlobalVars;

typedef struct PlayerBot {
    Moby *moby;
} PlayerBot;

extern PlayerBot D_L04_00289A14;
extern GlobalVars *pGV;
extern int HandleDamage__21GadgetBotStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    GadgetBotStateMachine *machine, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *source);
extern ApeInputDeviceBase *CONTROLLER_GetApeInputDevice__Fv(void);
extern void SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(ApeInputDeviceBase *device, int motor,
    float rate, float time);

/* A state machine returns -1 when none of its states took the damage. */
static __inline__ int IsHandled(int result)
{
    return result != -1;
}

int GadgetBot_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(Moby *self, float damage, int type,
    int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    GadgetBotState *state = self->state;

    if (self == D_L04_00289A14.moby) {
        if (IsHandled(HandleDamage__21GadgetBotStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
                &state->playerMachine, damage, type, strength, pos, dir, source))) {
            if (pGV->vibration && CONTROLLER_GetApeInputDevice__Fv() != 0) {
                SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(CONTROLLER_GetApeInputDevice__Fv(), 1,
                    1.0f, 0.5f);
            }
        }
    } else {
        HandleDamage__21GadgetBotStateMachinef14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(&state->machine,
            damage, type, strength, pos, dir, source);
    }
    return 0;
}
