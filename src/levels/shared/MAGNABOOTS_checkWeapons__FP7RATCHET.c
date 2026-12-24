/* MAGNABOOTS_checkWeapons__FP7RATCHET -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks the current weapon mode and state while the magnaboots are active,
 * updates the player's magnaboots mode and clears a linked flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_055AB0.c.
 */

typedef struct MAGNA_W {
    char pad00[0x45];
    unsigned char k45;
} MAGNA_W;

typedef struct RATCHET {
    char pad000[0x344];
    int i344;
    char pad348[0x29];
    unsigned char b371;
    char pad372[0x3B4 - 0x372];
    MAGNA_W *p3B4;
    char pad3B8[4];
    int i3BC;
    char pad3C0[0x3E4 - 0x3C0];
    int i3E4;
    char pad3E8[0xABA - 0x3E8];
    unsigned short us_ABA;
    char padABC[0xCE0 - 0xABC];
    int iCE0;
} RATCHET;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *self);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *self);
extern void SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(RATCHET *self, unsigned int a, unsigned int b, unsigned int c, float f1, float f2);

/* A byte-sized truth value, like the C++ bool. */
typedef struct Bool8 {
    unsigned char value;
} Bool8;

static __inline__ Bool8 IsActive(const RATCHET *self)
{
    Bool8 active;

    active.value = 0;
    if (self->b371 != 0) {
        active.value = self->i344 != 1;
    }
    return active;
}

void MAGNABOOTS_checkWeapons__FP7RATCHET(RATCHET *self)
{
    int mode;
    int state;
    MAGNA_W *w;

    if (self->p3B4 == 0)
        return;
    if (!IsActive(self).value)
        return;

    mode = WEAPON_GetCurrWeapMode__FP6PLAYER(self);
    state = WEAPON_GetCurrWeapState__FP6PLAYER(self);
    if (mode == 2 && state == 4) {
        if (self->us_ABA == 1) {
            if (self->i3BC == 0x1A)
                self->iCE0 = 6;
            else
                SECANIM_SetRightArmSecAnim__FP6PLAYERUiUiUiff(self, 0x19, 0, self->i3E4, 0.0f, 0.1f);
        } else {
            self->iCE0 = 6;
        }
        w = self->p3B4;
        if (w != 0) {
            if (w->k45 >= 4) {
                if (w->k45 < 0xFE)
                    w->k45 = 0;
            }
        }
    } else if (mode == 6 && state == 0xB) {
        self->iCE0 = 0xA;
    }
}
