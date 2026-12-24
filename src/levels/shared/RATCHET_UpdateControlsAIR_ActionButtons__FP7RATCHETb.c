/* RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb -- 472 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles the air action buttons: shows the player's weapon, or plays the
 * out-of-ammo sound when the weapon is empty, then fires the hypershot in the
 * air when the weapon is ready, the button is held and there is a target.
 * The null test of the controls, which always passes, and the call for the
 * weapon state, whose result is not used, are in the retail code.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_047598.c.
 */

typedef struct {
    char pad_00[0x42];
    unsigned short h42;
} GlobalVars;

typedef struct Controls {
    char pad_00[0x14];
    unsigned int held;          /* 0x14 */
    unsigned int pressed;       /* 0x18 */
    char pad_1C[0x8];
} Controls;

typedef struct RATCHET {
    char pad000[0x80];
    Controls controls;          /* 0x080 */
    char pad0A4[0x344 - 0xA4];
    int i344;
    char pad348[0x29];
    unsigned char b371;
    char pad372[1];
    unsigned char b373;
    char pad374[0x3B4 - 0x374];
    void *p3B4;
} RATCHET;

extern GlobalVars *pGV;
extern void *g_outOfAmmoSound;

extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(RATCHET *self, int show);
extern int GADGET_CanRunOutOfAmmo__FUi(unsigned int index);
extern int WEAPON_GetCurrWeapAmmo__FPC6PLAYER(RATCHET *self);
extern void MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(void *moby, void *snd, void *p, int a, int b, void *c, int d, void *e);
extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *self);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *self);
extern void *Hypershot_GetTarget__FP4Moby(void *moby);
extern int HOOKSHOT_AirShot__FP7RATCHETP4Moby(RATCHET *self, void *moby);

static __inline__ void TryAirShot(RATCHET *self, Controls *controls, unsigned char ready)
{
    int mode;
    void *h;

    if (ready == 0) {
        return;
    }
    mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);
    WEAPON_GetCurrWeapState__FP6PLAYER(self);
    if (mode != 7) {
        return;
    }
    if ((controls->held & 0x40) || (pGV->h42 != 0 && (controls->held & 0x200))) {
        h = self->p3B4;
        if (h != 0) {
            if (Hypershot_GetTarget__FP4Moby(h) != 0) {
                if (HOOKSHOT_AirShot__FP7RATCHETP4Moby(self, Hypershot_GetTarget__FP4Moby(self->p3B4)) != 0) {
                    self->b373 = 1;
                }
            }
        }
    }
}

void RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb(RATCHET *self, int a)
{
    Controls *controls = &self->controls;

    if (controls != 0) {
        if (a != 0 && self->p3B4 == 0 &&
            ((controls->held & 0x40) || (pGV->h42 != 0 && (controls->held & 0x200)))) {
            PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
        } else if (g_outOfAmmoSound != 0 && self->p3B4 != 0 &&
                   ((controls->pressed & 0x40) || (pGV->h42 != 0 && (controls->pressed & 0x200)))) {
            if (GADGET_CanRunOutOfAmmo__FUi(self->i344) != 0 && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self) == 0) {
                MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->p3B4, g_outOfAmmoSound, 0, 0, 0, 0, 0, 0);
            }
        }
        if (a != 0 && self->p3B4 != 0) {
            TryAirShot(self, controls, self->b371 != 0 && self->i344 != 1);
        }
    }
}
