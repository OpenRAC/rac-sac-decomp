/* ClankSnowboard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damages Clank on the snowboard: ignores the hit while he already reacts to one,
 * otherwise lowers the health, plays the reaction and shakes the controller.
 */

typedef struct VEC4 VEC4;
typedef struct ApeInputDeviceBase ApeInputDeviceBase;

typedef struct SnowboardState {
    char pad_00[0x74];
    unsigned int animFlags;     /* 0x74 */
    char pad_78[0xE4];
    int anim;                   /* 0x15C */
    char pad_160[0x14];
    int invulnerable;           /* 0x174 */
} SnowboardState;

typedef struct Moby {
    char pad_00[0x58];
    SnowboardState *state;      /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;               /* 0x274 */
} PLAYER;

typedef struct GlobalVars {
    char pad_00[0x44];
    int rumble;                 /* 0x44 */
} GlobalVars;

extern PLAYER *g_pActivePlayer;
extern GlobalVars *pGV;
extern void GLOBALVARS_CountPlayerDeath__Fv(void);
extern void ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(Moby *moby, int anim);
extern ApeInputDeviceBase *CONTROLLER_GetApeInputDevice__Fv(void);
extern void SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(ApeInputDeviceBase *self, int motor, float rate, float time);
extern void ClankVehicle_GetHitFlavor__Fv(void);

static __inline__ void Rumble(int motor, float rate, float time)
{
    if (pGV->rumble && CONTROLLER_GetApeInputDevice__Fv())
        SetRumbleRate__18ApeInputDeviceBase21ApeEInputRumbleMotorsff(CONTROLLER_GetApeInputDevice__Fv(), motor, rate, time);
}

int ClankSnowboard_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *moby, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction, Moby *source)
{
    SnowboardState *state = moby->state;
    PLAYER *player;

    if (state->anim == 10 || state->anim == 11 || state->anim == 15 || state->invulnerable > 0)
        return 1;

    player = g_pActivePlayer;
    player->health -= damage;
    if (player->health <= 0.0f) {
        GLOBALVARS_CountPlayerDeath__Fv();
        player->health = 0.0f;
        moby->flags |= 8;
        state->animFlags |= 1;
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 15);
        return 3;
    }
    if (type == 2) {
        Rumble(1, 1.0f, 2.0f);
        state->animFlags |= 1;
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 11);
    } else {
        Rumble(0, 1.0f, 0.5f);
        state->animFlags |= 1;
        ClankSnowboard_BlendAnim__FP4Moby18ClankSnowboardAnim(moby, 10);
        ClankVehicle_GetHitFlavor__Fv();
    }
    return 2;
}
