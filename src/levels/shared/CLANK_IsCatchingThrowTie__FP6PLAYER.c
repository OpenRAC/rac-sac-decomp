/* CLANK_IsCatchingThrowTie__FP6PLAYER -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells how far the catch of the thrown bow tie is: 0 when Clank is not
 * catching, 1 while he waits for it, 2 once it is caught.
 */

typedef struct WeaponCatch {
    int unk_00;
} WeaponCatch;

typedef struct PLAYER {
    char pad_000[0xD44];
    WeaponCatch *weaponState; /* 0xD44, current state of the weapon machine */
    char pad_D48[0x94];
    WeaponCatch weaponCatch; /* 0xDDC */
} PLAYER;

extern int ObjectCaught__11WeaponCatch(WeaponCatch *self);

int CLANK_IsCatchingThrowTie__FP6PLAYER(PLAYER *player)
{
    if (player->weaponState != &player->weaponCatch) {
        return 0;
    }
    return ObjectCaught__11WeaponCatch(player->weaponState) ? 2 : 1;
}
