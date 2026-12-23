/* MAGNABOOTS_TestSecFireWeapon__FP7RATCHET -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * While the magnaboots are on and their second fire is allowed, asks for the
 * state of the weapon when it is in mode 2.
 */

typedef struct RATCHET {
    char pad_000[0x344];
    int mode;                       /* 0x344 */
    char pad_348[0x29];
    unsigned char enabled;          /* 0x371 */
    char pad_372[0x42];
    int weapon;                     /* 0x3B4 */
} RATCHET;

extern int WEAPON_GetCurrWeapMode__FP6PLAYER(RATCHET *player);
extern int WEAPON_GetCurrWeapState__FP6PLAYER(RATCHET *player);

static __inline__ void UpdateState(RATCHET *self, unsigned char canFire)
{
    if (canFire && WEAPON_GetCurrWeapMode__FP6PLAYER(self) == 2)
        WEAPON_GetCurrWeapState__FP6PLAYER(self);
}

void MAGNABOOTS_TestSecFireWeapon__FP7RATCHET(RATCHET *self)
{
    if (self->weapon != 0)
        UpdateState(self, self->enabled && self->mode != 1);
}
