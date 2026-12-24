/* PLAYER_WeaponSelect__FP6PLAYER -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Handles a pending weapon request: opens the weapon menu, switches to the asked
 * weapon, or draws the last one when an attack button is pressed empty-handed.
 * The request is tested against zero twice, as in the retail code.
 */

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

typedef struct PlayerControls {
    char pad_00[0x18];
    unsigned int pressed;           /* 0x18 */
    char pad_1C[0xC];
} PlayerControls;

typedef struct PLAYER {
    char pad_000[0x80];
    PlayerControls controls;        /* 0x080 */
    char pad_0A8[0x29C];
    int weapon;                     /* 0x344 */
    int nextWeapon;                 /* 0x348 */
    int lastWeapon;                 /* 0x34C */
    char pad_350[0x14];
    int requestedWeapon;            /* 0x364 */
    char pad_368[0xB];
    unsigned char weaponLocked;     /* 0x373 */
} PLAYER;

extern GlobalVars *pGV;
extern unsigned int PAUSEMODE_SetPauseMode__FUibT1(int mode, unsigned char a, int b);

void PLAYER_WeaponSelect__FP6PLAYER(PLAYER *self)
{
    PlayerControls *controls = &self->controls;
    int requested = self->requestedWeapon;

    if (requested == 0x1A) {
        self->requestedWeapon = 0;
        PAUSEMODE_SetPauseMode__FUibT1(0x10, 0, 0);
        return;
    }
    if (self->weaponLocked) {
        self->requestedWeapon = 0;
        return;
    }
    self->requestedWeapon = 0;
    if (requested != 0) {
        if (requested != self->weapon && requested != 0) {
            self->nextWeapon = requested;
            return;
        }
    }
    if ((controls->pressed & 0x40) || (pGV->unk_42 != 0 && (controls->pressed & 0x200))) {
        if (self->weapon == 0) {
            self->nextWeapon = self->lastWeapon;
        }
    }
}
