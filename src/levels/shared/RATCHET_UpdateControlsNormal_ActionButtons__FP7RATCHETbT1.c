/* RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1 -- 1332 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the action buttons into the next player state: first person view,
 * zipline, jump, bolt crank, and the use or release of the held weapon.
 * The null test of the controls, which always passes, is in the retail code.
 * Two branches of the jump select the same state 3; the retail code tests both
 * conditions and shares one store.
 */

typedef struct GlobalVars {
    char pad_00[0x40];
    unsigned short sideways;     /* 0x40 */
    unsigned short altButtons;   /* 0x42 */
} GlobalVars;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;          /* 0x45 */
} Moby;

typedef struct Controls {
    char pad_00[0x14];
    unsigned int held;           /* 0x14 */
    unsigned int pressed;        /* 0x18 */
    char pad_1C[0x4];
    float stickY;                /* 0x20 */
} Controls;

typedef union RatchetFlags {
    unsigned int words[2];
    struct {
        unsigned int field_00;   /* 0x00 */
        unsigned int pad_0 : 11; /* 0x04 */
        unsigned int flag_11 : 1;
        unsigned int pad_12 : 13;
        unsigned int flag_25 : 1;
        unsigned int pad_26 : 6;
    } __attribute__((aligned(8))) bits;
} RatchetFlags;

typedef struct Bool {
    unsigned char value;
} Bool;

typedef struct RATCHET {
    char pad_000[0x80];
    Controls controls;           /* 0x080 */
    char pad_0A4[0x1B8 - 0xA4];
    int field_1B8;               /* 0x1B8 */
    char pad_1BC[0x260 - 0x1BC];
    RatchetFlags flags;          /* 0x260 */
    char pad_268[0x344 - 0x268];
    unsigned int gadget;         /* 0x344 */
    char pad_348[0x371 - 0x348];
    unsigned char gadgetInHand;  /* 0x371 */
    char pad_372;
    unsigned char field_373;     /* 0x373 */
    char pad_374[0x3B4 - 0x374];
    Moby *weapon;                /* 0x3B4 */
    char pad_3B8[0xAB6 - 0x3B8];
    short nextState;             /* 0xAB6 */
} RATCHET;

extern struct {
    GlobalVars *ptr;
} pGV;
extern void *g_outOfAmmoSound;

extern int FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(RATCHET *self, unsigned int *pressed);
extern void *ZIPLINE_TestEnterState__FP7RATCHET(RATCHET *self);
extern int BOLTCRANK_TestEnterState__FP7RATCHET(RATCHET *self);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *self, unsigned int weapon);
extern int GADGET_CanRunOutOfAmmo__FUi(unsigned int gadget);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(const RATCHET *self);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *self);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *self);
extern int Hypershot_GetTarget__FP4Moby(Moby *moby);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(
    Moby *moby, void *sound, void **handle, int a, int b, void **c, int d, void **e);

static __inline__ int HasGadget(RATCHET *self)
{
    return self->gadget != 1;
}

static __inline__ Bool IsWeaponReady(RATCHET *self)
{
    Bool ready;

    ready.value = self->gadgetInHand && HasGadget(self);
    return ready;
}

static __inline__ void ResetMode(Moby *moby)
{
    if (moby != 0) {
        if (moby->mode >= 4) {
            if (moby->mode < 0xFE) {
                moby->mode = 0;
            }
        }
    }
}

static __inline__ void StartJump(RATCHET *self, Controls *controls)
{
    if (!((self->flags.words[1] >> 20) & 1)
        || !(pGV.ptr->sideways ? (controls->held & 8) != 0 : controls->stickY < -0.4f)) {
        self->nextState = 3;
        return;
    }
    if (HasGadget(self)) {
        self->field_1B8 = 0;
        self->nextState = 0x2E;
    } else {
        self->nextState = 3;
    }
}

void RATCHET_UpdateControlsNormal_ActionButtons__FP7RATCHETbT1(RATCHET *self, int fire, int release)
{
    Controls *controls = &self->controls;
    unsigned int held;

    if (controls == 0) {
        return;
    }

    held = controls->held;
    if (FIRSTPERSON_CheckEnterState__FP6PLAYERPUi(self, &self->controls.pressed)) {
        self->nextState = 0x1F;
    }

    if ((controls->pressed & 0x80) || (pGV.ptr->altButtons && (controls->pressed & 0x100))) {
        if (ZIPLINE_TestEnterState__FP7RATCHET(self)) {
            self->nextState = 0x17;
            return;
        }
        StartJump(self, controls);
        controls->pressed &= ~0x80;
        if (pGV.ptr->altButtons) {
            controls->pressed &= ~0x100;
        }
        return;
    }

    if ((controls->pressed & 0x20) && !self->field_373 && !self->flags.bits.flag_11 && !self->flags.bits.flag_25) {
        if (BOLTCRANK_TestEnterState__FP7RATCHET(self)) {
            self->nextState = 0x14;
            return;
        }
        WEAPON_SetNextWeapon__FP6PLAYERUi(self, 1);
        self->nextState = 9;
        return;
    }

    if (self->nextState == -1 && (held & 0x2000)) {
        self->nextState = 1;
        return;
    }

    if (g_outOfAmmoSound != 0 && self->weapon != 0
        && ((controls->pressed & 0x40) || (pGV.ptr->altButtons && (controls->pressed & 0x200)))
        && GADGET_CanRunOutOfAmmo__FUi(self->gadget)
        && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self) == 0) {
        MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(
            self->weapon, g_outOfAmmoSound, 0, 0, 0, 0, 0, 0);
    }

    if (fire && self->weapon != 0 && IsWeaponReady(self).value) {
        int mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);
        int state = WEAPON_GetCurrWeapState__FP6PLAYER(self);

        if (mode == 2 && state == 4) {
            self->nextState = 0x15;
            ResetMode(self->weapon);
        }
        if (mode == 3) {
            if (state == 8) {
                self->nextState = 0x31;
                ResetMode(self->weapon);
            } else if (state == 9) {
                self->nextState = 0x37;
                ResetMode(self->weapon);
            }
        }
        if (mode == 4 && state == 5) {
            self->nextState = 0x1C;
            ResetMode(self->weapon);
        }
        if (mode == 5 && (state == 6 || state == 4)) {
            self->nextState = 0x3D;
            ResetMode(self->weapon);
        }
        if (mode == 8 && state == 10) {
            self->nextState = 0x36;
        }
        if (mode == 7
            && ((controls->held & 0x40) || (pGV.ptr->altButtons && (controls->held & 0x200)))
            && self->weapon != 0 && Hypershot_GetTarget__FP4Moby(self->weapon)) {
            self->nextState = 0x21;
            self->field_373 = 1;
        }
    }

    if ((fire || release) && self->weapon != 0 && IsWeaponReady(self).value) {
        int mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);
        int state = WEAPON_GetCurrWeapState__FP6PLAYER(self);

        if (mode == 6 && state == 11) {
            self->nextState = 0x3E;
        } else if (mode == 16 && state == 20) {
            self->nextState = 0x41;
            ResetMode(self->weapon);
        } else if (mode == 17 && state == 21) {
            self->nextState = 0x47;
            ResetMode(self->weapon);
        }
    }
}
