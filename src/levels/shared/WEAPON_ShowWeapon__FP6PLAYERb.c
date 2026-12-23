/* WEAPON_ShowWeapon__FP6PLAYERb -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows or hides the weapon in the player's hand. Hiding removes its object;
 * showing starts to bring the current weapon out again.
 */

struct Moby;

typedef struct PLAYER {
    char pad_000[0x264];
    int abilities;                          /* 0x264 */
    char pad_268[0xDC];
    unsigned int currentWeapon;             /* 0x344 */
    int field_348;                          /* 0x348 */
    char pad_34C[0x18];
    unsigned int nextWeapon;                /* 0x364 */
    int weaponState;                        /* 0x368 */
    char pad_36C[5];
    unsigned char gadgetInHand;             /* 0x371 */
    char pad_372[0x42];
    struct Moby *weaponMoby;                /* 0x3B4 */
} PLAYER;

extern void MOBY_DestroyMobyCompletely__FP4Mobyb(struct Moby *moby, int force);
extern void WEAPON_Update__FP6PLAYERf(PLAYER *player, float dt);

void WEAPON_ShowWeapon__FP6PLAYERb(PLAYER *player, int show)
{
    if (show) {
        if (player->weaponState == 0x19) {
            if (player->currentWeapon == 0) {
                player->weaponState = 0;
            } else {
                player->weaponState = 2;
                WEAPON_Update__FP6PLAYERf(player, 0.0f);
            }
        }
    } else if (player->weaponState != 0x19) {
        player->weaponState = 0x19;
        if (player->weaponMoby != 0) {
            MOBY_DestroyMobyCompletely__FP4Mobyb(player->weaponMoby, 1);
            player->weaponMoby = 0;
        }
        player->nextWeapon = 0;
        player->abilities &= ~0x800;
        player->gadgetInHand = 0;
        player->field_348 = 0;
    }
}
