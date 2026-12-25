/* RATCHET_CheckHyperShot__FP7RATCHET -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the hypershot when its button is pressed, the player owns it and a
 * hook target is near. Returns whether it was selected.
 */

typedef struct Controls {
    char pad_00[0x18];
    unsigned int pressed;       /* 0x18 */
} Controls;

typedef struct RATCHET {
    char pad_00[0x80];
    Controls controls;          /* 0x80 */
    char pad_9C[0xAD4 - 0x9C];
    float unk_AD4;              /* 0xAD4 */
} RATCHET;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short altButtons;  /* 0x42 */
} GlobalVars;

extern GlobalVars *pGV;

extern int WEAPON_PlayerHasWeapon__FP6PLAYERUi(RATCHET *player, unsigned int id);
extern void *HOOKSHOT_FindNearPlayer__FP7RATCHETb(RATCHET *self, int flag);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *player, unsigned int weapon);

int RATCHET_CheckHyperShot__FP7RATCHET(RATCHET *self)
{
    Controls *controls = &self->controls;
    unsigned int pressed;

    if (self->unk_AD4 == 0.0f) {
        pressed = controls->pressed;
        if ((pressed & 0x40) || (pGV->altButtons != 0 && (pressed & 0x200))) {
            if (WEAPON_PlayerHasWeapon__FP6PLAYERUi(self, 0x16)
                && HOOKSHOT_FindNearPlayer__FP7RATCHETb(self, 0)) {
                WEAPON_SetNextWeapon__FP6PLAYERUi(self, 0x16);
                return 1;
            }
        }
    }
    return 0;
}
