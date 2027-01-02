/* GCSHIP_WeaponControlInput__Fv -- 396 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Chooses which weapon the player's ship fires this frame from the buttons,
 * the running charged shot and its cooldown, and keeps the ammo counter of
 * the HUD up to date.
 */

typedef struct {
    char pad_000[0x124];
    int buttonsHeld;            /* 0x124 */
    int buttonsPressed;         /* 0x128 */
    char pad_12C[0x10];
    float stunTime;             /* 0x13C */
    char pad_140[0x20];
    unsigned char controllable; /* 0x160 */
    char pad_161[0x3];
    int weapon;                 /* 0x164 */
    char pad_168[0x74];
    float shotDelay[2];         /* 0x1DC */
    float shotCooldown;         /* 0x1E4 */
    float shotTime;             /* 0x1E8 */
    int ammo;                   /* 0x1EC */
} GCSHIP;

typedef struct {
    char pad_00[0x42];
    unsigned short unk_42;      /* 0x42 */
} GlobalVars;

extern GCSHIP g_gcship;
extern GlobalVars *pGV;

extern void HUD_SetAmmoCounterIcon__Fi(int icon);
extern void HUD_SetAmmoCounterMaxAmmo__Fi(int ammo);
extern void HUD_SetAmmoCounterAmmount__Fi(int ammo);

static __inline__ int IsReady(void)
{
    return g_gcship.stunTime <= 0.0f;
}

void GCSHIP_WeaponControlInput__Fv(void)
{
    int i;
    unsigned char ready;

    HUD_SetAmmoCounterIcon__Fi(25);
    HUD_SetAmmoCounterMaxAmmo__Fi(20);
    g_gcship.weapon = -1;
    g_gcship.shotTime -= 1.6f / 50.0f;
    if (g_gcship.shotTime > 0.0f) {
        g_gcship.weapon = 1;
        return;
    }
    g_gcship.shotCooldown -= 1.0f;
    if (!g_gcship.controllable)
        return;
    ready = IsReady();
    if (!ready)
        return;
    if (g_gcship.buttonsHeld & 0x10) {
        g_gcship.weapon = 2;
    } else if ((g_gcship.buttonsPressed & 0x20) && g_gcship.shotCooldown <= 0.0f) {
        if (g_gcship.ammo > 0) {
            g_gcship.shotTime = 1.0f;
            g_gcship.weapon = 1;
            g_gcship.shotCooldown = 0.0f;
            for (i = 0; i < 2; i++)
                g_gcship.shotDelay[i] = i * 0.5f;
            g_gcship.ammo--;
        }
        HUD_SetAmmoCounterAmmount__Fi(g_gcship.ammo);
    } else if ((g_gcship.buttonsHeld & 0xC0) || (pGV->unk_42 != 0 && (g_gcship.buttonsHeld & 0x200))) {
        g_gcship.weapon = 0;
    } else {
        g_gcship.weapon = -1;
    }
}
