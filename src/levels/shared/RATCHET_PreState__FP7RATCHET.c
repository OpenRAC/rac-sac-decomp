/* RATCHET_PreState__FP7RATCHET -- 1584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the per-state permission flags of Ratchet before the current state
 * is updated, and turns the secondary animation on for the states that use it.
 * Several groups of cases have the same body; the retail code keeps a separate
 * block for each of these groups as well.
 */

typedef struct StateFlags {
    unsigned long low : 32;
    unsigned char bit32 : 1;
    unsigned char bit33 : 1;
    unsigned char bit34 : 1;
    unsigned char bit35 : 1;
    unsigned char bit36 : 1;
    unsigned char bit37 : 1;
    unsigned char bit38 : 1;
    unsigned char bit39 : 1;
    unsigned char bit40 : 1;
    unsigned char bit41 : 1;
    unsigned char bit42 : 1;
    unsigned char bit43 : 1;
    unsigned char bit44 : 1;
    unsigned char bit45 : 1;
    unsigned char bit46 : 1;
    unsigned char bit47 : 1;
    unsigned char bit48 : 1;
    unsigned char bit49 : 1;
    unsigned char bit50 : 1;
    unsigned char bit51 : 1;
    unsigned char bit52 : 1;
    unsigned char bit53 : 1;
    unsigned char bit54 : 1;
    unsigned char bit55 : 1;
    unsigned char bit56 : 1;
    unsigned char bit57 : 1;
    unsigned char bit58 : 1;
    unsigned char bit59 : 1;
    unsigned char bit60 : 1;
    unsigned char bit61 : 1;
    unsigned char bit62 : 1;
    unsigned char bit63 : 1;
} StateFlags;

typedef struct RATCHET {
    char pad_0[0x260];
    StateFlags flags;       /* 0x260 */
    char pad_268[0xDC];
    int weaponState;        /* 0x344 */
    char pad_348[0x76C];
    short state;            /* 0xAB4 */
} RATCHET;

extern void SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(RATCHET *self);
extern void PLAYER_EnableSecondaryAnim__FP6PLAYER(RATCHET *self);

void RATCHET_PreState__FP7RATCHET(RATCHET *self)
{
    switch (self->state) {
    case 0:
        self->flags.bit32 = 1;
        self->flags.bit37 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit48 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        if (self->weaponState != 1 && self->weaponState != 7) {
            SECANIM_EnablebRightArmSecEnabled__FP6PLAYER(self);
        }
        break;
    case 65:
    case 66:
    case 67:
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 71:
    case 72:
    case 73:
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 21:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 55:
        self->flags.bit37 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        /* fall through */
    case 49:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 28:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 61:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 62:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 0;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 1:
        self->flags.bit37 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit48 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 2:
    case 45:
        self->flags.bit39 = 1;
        self->flags.bit37 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        self->flags.bit48 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 13:
        self->flags.bit37 = 1;
        self->flags.bit38 = 1;
        self->flags.bit61 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 3:
    case 46:
        self->flags.bit54 = 1;
        self->flags.bit37 = 1;
        self->flags.bit44 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 4:
    case 47:
    case 57:
        self->flags.bit54 = 1;
        self->flags.bit44 = 1;
        self->flags.bit37 = 1;
        self->flags.bit38 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 5:
        self->flags.bit44 = 1;
        self->flags.bit39 = 1;
        self->flags.bit37 = 1;
        self->flags.bit33 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 51:
        self->flags.bit54 = 1;
        self->flags.bit44 = 1;
        self->flags.bit37 = 1;
        break;
    case 6:
        self->flags.bit54 = 1;
        self->flags.bit44 = 1;
        self->flags.bit37 = 1;
        PLAYER_EnableSecondaryAnim__FP6PLAYER(self);
        break;
    case 17:
    case 70:
    case 76:
        self->flags.bit33 = 1;
        break;
    case 12:
        self->flags.bit54 = 1;
        self->flags.bit38 = 1;
        self->flags.bit61 = 1;
        break;
    case 7:
    case 8:
    case 14:
    case 15:
    case 16:
    case 27:
    case 56:
    case 68:
    case 69:
    case 74:
    case 75:
        self->flags.bit54 = 1;
        break;
    case 9:
    case 10:
    case 11:
    case 32:
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit61 = 1;
        self->flags.bit63 = 1;
        break;
    case 18:
        self->flags.bit33 = 1;
        self->flags.bit32 = 1;
        self->flags.bit61 = 1;
        break;
    case 20:
    case 59:
        self->flags.bit33 = 1;
        break;
    case 36:
    case 42:
        self->flags.bit33 = 1;
        break;
    case 54:
        self->flags.bit32 = 1;
        self->flags.bit39 = 1;
        self->flags.bit33 = 1;
        self->flags.bit44 = 1;
        break;
    case 58:
    case 60:
        self->flags.bit33 = 1;
        break;
    case 43:
        self->flags.bit33 = 0;
        break;
    }
}
