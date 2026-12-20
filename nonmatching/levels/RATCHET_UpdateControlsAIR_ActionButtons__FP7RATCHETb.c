/* RATCHET_UpdateControlsAIR_ActionButtons__FP7RATCHETb -- 472 bytes. LEVEL3.REL 0x115ED8 (5 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: always-true test on an address (null test on
 * &self->member):: pad = (unsigned int *)((char *)self + 0x80); if (pad !=
 * 0) {... }. Without it: Without the test: first difference at body byte
 * 0x20, 108 words differ, 468 bytes against 472 (0/5).
 *
 * Handles the air action buttons: shows the player's weapon, or plays the
 * out-of-ammo sound when the weapon is empty, then arms the hypershot air
 * shot when the weapon is ready and the button is held.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_047598.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
typedef struct {
    char pad_00[0x42];
    unsigned short h42;
} GlobalVars;

typedef struct RATCHET {
    char pad000[0x344];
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

static __inline__ void follow(RATCHET *self, unsigned int *pad, unsigned char ok)
{
    int mode;
    void *h;

    if (ok == 0) {
        return;
    }
    mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);
    WEAPON_GetCurrWeapState__FP6PLAYER(self);
    if (mode != 7) {
        return;
    }
    if ((pad[5] & 0x40) || (pGV->h42 != 0 && (pad[5] & 0x200))) {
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
    unsigned int *pad;

    pad = (unsigned int *)((char *)self + 0x80);
    if (pad != 0) {
        if (a != 0 && self->p3B4 == 0 &&
            ((pad[5] & 0x40) || (pGV->h42 != 0 && (pad[5] & 0x200)))) {
            PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
        } else if (g_outOfAmmoSound != 0 && self->p3B4 != 0 &&
                   ((pad[6] & 0x40) || (pGV->h42 != 0 && (pad[6] & 0x200)))) {
            if (GADGET_CanRunOutOfAmmo__FUi(self->i344) != 0 && WEAPON_GetCurrWeapAmmo__FPC6PLAYER(self) == 0) {
                MOBY_PlayOldSound__FP4MobyP9GDE_SoundPP14SND_PositionalbiT3iT3(self->p3B4, g_outOfAmmoSound, 0, 0, 0, 0, 0, 0);
            }
        }
        if (a != 0 && self->p3B4 != 0) {
            follow(self, pad, self->b371 != 0 && self->i344 != 1);
        }
    }
}
