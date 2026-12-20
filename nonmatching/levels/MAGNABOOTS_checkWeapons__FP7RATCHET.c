/* MAGNABOOTS_checkWeapons__FP7RATCHET -- 296 bytes. LEVEL3.REL 0x13EBA0 (5 placements).
 *
 * Not a match under AGENTS.md. Profile gnu-ee-20261015:-O2 -G0. This form
 * links exactly at every placement, but only through a construct the rules
 * do not accept: disguised expression / steering:: 'long long flag = 0; if
 * (b371 != 0) { t = i344 != 1; flag = t; } if ((flag & 0xFF) == 0) return;'
 * - a 64-bit flag with a temp and a mask standing in for a bool, in place
 * of 'b371 == 0 || i344 == 1'. Without it: first difference at body byte
 * 0x10, 0 of 5 placements exact: the clean form keeps the constant 1 in a
 * saved register and branches on it, while the retail builds the flag with
 * a set-on-less-than and an exclusive or and masks it to a byte.
 *
 * Checks the current weapon mode and state while the magnaboots are active,
 * updates the player's magnaboots mode and clears a linked flag.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_055AB0.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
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

void MAGNABOOTS_checkWeapons__FP7RATCHET(RATCHET *self)
{
    long long flag;
    int t;
    int mode;
    int state;
    MAGNA_W *w;

    if (self->p3B4 == 0)
        return;
    flag = 0;
    if (self->b371 != 0) {
        t = self->i344 != 1;
        flag = t;
    }
    if ((flag & 0xFF) == 0)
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
