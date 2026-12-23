/* PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hurts the player through the damage handler of his current form, with a
 * short rumble of the controller. Nothing happens while damage is switched
 * off, or while he is still recovering when the caller asks for that check.
 */

typedef struct Moby Moby;
typedef struct PLAYER PLAYER;
typedef struct ApeInputDeviceBase ApeInputDeviceBase;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    char pad_00[0x18];
    int (*damage)(PLAYER *self, float amount, int type, int strength,
                  const VEC4 *position, const VEC4 *direction, Moby *source);  /* 0x18 */
} PlayerHandlers;

struct PLAYER {
    char pad_000[0x28C];
    int recovering;             /* 0x28C */
    char pad_290[0x2E4];
    PlayerHandlers *handlers;   /* 0x574 */
};

typedef struct {
    char pad_00[0x44];
    int rumbleEnabled;          /* 0x44 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char D_L01_0027DD88;

extern ApeInputDeviceBase *CONTROLLER_GetApeInputDevice__Fv(void);
extern void SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(
    ApeInputDeviceBase *self, int motors, float rate, float duration);

int PLAYER_Damage__FP6PLAYERf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Mobyb(
    PLAYER *self, float amount, int type, int strength, const VEC4 *position,
    const VEC4 *direction, Moby *source, int checkRecovery)
{
    if (!D_L01_0027DD88 && (!checkRecovery || !self->recovering) && self->handlers->damage != 0) {
        if (pGV->rumbleEnabled && CONTROLLER_GetApeInputDevice__Fv()) {
            SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(
                CONTROLLER_GetApeInputDevice__Fv(), 1, 1.0f, 0.5f);
        }
        return self->handlers->damage(self, amount, type, strength, position, direction, source);
    }
    return 0;
}
