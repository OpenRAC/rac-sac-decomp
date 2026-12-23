/* WEAPON_SetNextWeaponForced__FP6PLAYERUi -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches the player to another weapon at once and remembers the choice in the
 * saved game data.
 */

typedef struct GadgetState {
    char pad_00[0x44];
    int playerIndex;                        /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x344];
    unsigned int currentWeapon;             /* 0x344 */
    int field_348;                          /* 0x348 */
    unsigned int recentWeapons[2];          /* 0x34C */
    char pad_354[0x14];
    int weaponState;                        /* 0x368 */
    char pad_36C[5];
    unsigned char gadgetInHand;             /* 0x371 */
    char pad_372[0x202];
    GadgetState *gadgets;                   /* 0x574 */
} PLAYER;

/* The weapons remembered for one player. */
typedef struct SavedWeapons {
    unsigned int current;                   /* 0x00 */
    unsigned int recent[2];                 /* 0x04 */
    char pad_0C[0x28];
} SavedWeapons;

typedef struct GlobalVars {
    char pad_00000[0x198D0];
    SavedWeapons weapons[2];                /* 0x198D0 */
} GlobalVars;

typedef struct GlobalVarsRef {
    GlobalVars *vars;                       /* 0x00 */
} GlobalVarsRef;

extern GlobalVarsRef pGV;
extern void WEAPON_Update__FP6PLAYERf(PLAYER *player, float dt);

void WEAPON_SetNextWeaponForced__FP6PLAYERUi(PLAYER *player, unsigned int weapon)
{
    if (player->currentWeapon != weapon) {
        player->weaponState = 2;
        if (player->currentWeapon != 1 && weapon != 1) {
            player->recentWeapons[1] = player->currentWeapon;
            player->recentWeapons[0] = weapon;
        }
        player->currentWeapon = weapon;
        player->field_348 = 0;
        player->gadgetInHand = 0;
        pGV.vars->weapons[player->gadgets->playerIndex].current = weapon;
        pGV.vars->weapons[player->gadgets->playerIndex].recent[0] = player->recentWeapons[0];
        pGV.vars->weapons[player->gadgets->playerIndex].recent[1] = player->recentWeapons[1];
        WEAPON_Update__FP6PLAYERf(player, 0.0f);
    }
}
