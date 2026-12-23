/* GCSHIP_GrantAmmo__Fi -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds missiles to the ship, up to 20, shows the pickup help when the count
 * went up and refreshes the ammo counter.
 */

typedef struct {
    char pad_000[0x1EC];
    int ammo;               /* 0x1EC */
} GCSHIP;

extern GCSHIP g_gcship;
extern const char D_L24_00259D18[];     /* "ht_gcs_collect_missles" */

extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_SetAmmoCounterAmmount__Fi(int amount);

static __inline__ int Min(int a, int b)
{
    return b <= a ? b : a;
}

void GCSHIP_GrantAmmo__Fi(int amount)
{
    int previous = g_gcship.ammo;
    int ammo = previous + amount;

    g_gcship.ammo = Min(ammo, 20);
    if (previous < g_gcship.ammo) {
        HUDHELP_showHelp__FPCciUibT3(D_L24_00259D18, -190, 0xFFFFFFFF, 1, 0);
    }
    HUD_SetAmmoCounterAmmount__Fi(g_gcship.ammo);
}
