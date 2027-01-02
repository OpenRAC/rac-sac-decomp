/* GCS_ProcessPickups__F12GCS_PickupIDi -- 412 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Credits collected ammo, bolt or health pickups: the scaled amount is added to
 * a running total and its whole part is granted.
 */

typedef struct GCS {
    char pad_00000[0x4417C];
    float boltScale;            /* 0x4417C */
    char pad_44180[0x0C];
    float ammo;                 /* 0x4418C */
    float bolts;                /* 0x44190 */
    float health;               /* 0x44194 */
} GCS;

extern GCS g_gcs;
extern float D_L24_0025AA48;
extern float D_L24_0025AA50;

extern void HUD_SetAmmoCounterCharge__Ff(float charge);
extern void HUD_ShowHealth__Fi(int frames);
extern void GCSHIP_GrantAmmo__Fi(int amount);
extern void GCSHIP_GrantHealth__Fi(int amount);
extern void PLAYER_GrantBolts__Fi(int amount);

void GCS_ProcessPickups__F12GCS_PickupIDi(int pickup, int count)
{
    switch (pickup) {
    case 0: {
        int amount;

        g_gcs.ammo += count * D_L24_0025AA48;
        amount = (int)g_gcs.ammo;
        HUD_SetAmmoCounterCharge__Ff(g_gcs.ammo - (float)amount);
        if (amount > 0) {
            GCSHIP_GrantAmmo__Fi(amount);
            g_gcs.ammo -= (float)amount;
        }
        break;
    }
    case 1: {
        int amount;

        g_gcs.bolts += count * g_gcs.boltScale;
        amount = (int)g_gcs.bolts;
        if (amount > 0) {
            PLAYER_GrantBolts__Fi(amount);
            g_gcs.bolts -= (float)amount;
        }
        break;
    }
    case 2: {
        int amount;

        g_gcs.health += count * D_L24_0025AA50;
        amount = (int)g_gcs.health;
        HUD_ShowHealth__Fi(75);
        if (amount > 0) {
            GCSHIP_GrantHealth__Fi(amount);
            g_gcs.health -= (float)amount;
        }
        break;
    }
    }
}
