/* RATCHET_UpdateControlsCrouch_ActionButtons__FP7RATCHET -- 552 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the action buttons while Ratchet crouches: jumps, the click of an empty
 * weapon, the wrench throw and the crouched shot of the weapon in hand.
 */
typedef struct {
    char pad_00[0x18];
    unsigned int buttons;           /* 0x18 */
} Controls;

typedef struct {
    char pad_00[0x42];
    unsigned short altControls;     /* 0x42 */
} GlobalVars;

typedef struct Moby Moby;

typedef struct GDE_Sound GDE_Sound;
typedef struct SND_Positional SND_Positional;

typedef struct {
    char pad_000[0x80];
    Controls controls;              /* 0x080 */
    char pad_09C[0x98];
    float moveSpeed;                /* 0x134 */
    char pad_138[0x20C];
    unsigned int weapon;            /* 0x344 */
    char pad_348[0x29];
    unsigned char gadgetInHand;     /* 0x371 */
    char pad_372[1];
    unsigned char unk_373;          /* 0x373 */
    char pad_374[0x40];
    Moby *weaponMoby;               /* 0x3B4 */
    char pad_3B8[0x6FE];
    short nextState;                /* 0xAB6 */
    char pad_AB8[0xDC];
    Moby *clankPart;                /* 0xB94 */
} RATCHET;

typedef struct {
    GlobalVars *ptr;
} GlobalVarsHolder;

extern GlobalVarsHolder pGV;
extern GDE_Sound *g_outOfAmmoSound;

extern int GADGET_CanRunOutOfAmmo__FUi(unsigned int gadget);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const RATCHET *self);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(Moby *moby, GDE_Sound *sound, SND_Positional **handle, unsigned char a, int b, SND_Positional **c, int d, SND_Positional **e);
extern int Wrench_TestWrenchThrow__FP4Moby(Moby *moby);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *self, unsigned int weapon);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *self);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *self);

static __inline__ int HasGadget(const RATCHET *self)
{
    return self->weapon != 1;
}

/* A byte-sized truth value, like the C++ bool. */
typedef struct {
    unsigned char value;
} Bool;

static __inline__ Bool IsWeaponReady(const RATCHET *self)
{
    Bool ready;

    ready.value = self->gadgetInHand && HasGadget(self);
    return ready;
}

void RATCHET_UpdateControlsCrouch_ActionButtons__FP7RATCHET(RATCHET *self)
{
    Controls *controls = &self->controls;

    if (controls == 0)
        return;
    if ((controls->buttons & 0x80) || (pGV.ptr->altControls && (controls->buttons & 0x100))) {
        if (self->clankPart != 0) {
            if (self->moveSpeed < 0.001f)
                self->nextState = 0x3F;
            else
                self->nextState = 0xC;
        } else {
            self->nextState = 3;
            controls->buttons &= ~0x80;
            if (pGV.ptr->altControls)
                controls->buttons &= ~0x100;
        }
    } else if (g_outOfAmmoSound != 0 && self->weaponMoby != 0
               && ((controls->buttons & 0x40) || (pGV.ptr->altControls && (controls->buttons & 0x200)))
               && GADGET_CanRunOutOfAmmo__FUi(self->weapon)
               && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self) == 0) {
        MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->weaponMoby, g_outOfAmmoSound, 0, 0, 0, 0, 0, 0);
    }
    if ((controls->buttons & 0x20) && !self->unk_373
        && (self->weapon != 1 || Wrench_TestWrenchThrow__FP4Moby(self->weaponMoby))) {
        if (self->weapon != 1)
            WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
        self->nextState = 0x20;
    } else if (self->weaponMoby != 0 && IsWeaponReady(self).value
               && WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 6
               && WEAPON_GetCurrWeapState__FP6PLAYER(self) == 0xB) {
        self->nextState = 0x3E;
    }
}
