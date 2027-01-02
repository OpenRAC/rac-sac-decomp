/* GCSPICKUP_PostUpdate__Fv -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Hands the collected pickups to the player and animates the flash of each
 * pickup counter on the HUD.
 */

typedef struct PickupType {
    char pad_00[0x30];
    int collected;              /* 0x30 */
    float flash;                /* 0x34 */
    float flashSpeed;           /* 0x38 */
} PickupType;

extern PickupType g_gcspickup[];

extern void GCS_ProcessPickups__F12GCS_PickupIDi(int id, int count);
extern void GCSPICKUP_DrawHudFlash__F12GCS_PickupID(int id);

void GCSPICKUP_PostUpdate__Fv(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        PickupType *pickup = &g_gcspickup[i];
        float speed;

        if (pickup->collected != 0) {
            float kick;

            GCS_ProcessPickups__F12GCS_PickupIDi(i, pickup->collected);
            kick = pickup->collected * 0.5f;
            pickup->flashSpeed += kick;
            if (pickup->flashSpeed > 0.0f)
                pickup->flashSpeed = 0.0f;
            pickup->flash += kick;
            if (pickup->flash > 1.0f)
                pickup->flash = 1.0f;
        }
        speed = (pickup->flashSpeed + pickup->flash * (5.0f * (1.0f / 25.0f))) * 0.846481681f;
        pickup->flash = speed + pickup->flash * 0.846481681f;
        pickup->flashSpeed = speed - pickup->flash * (5.0f * (1.0f / 25.0f));
        GCSPICKUP_DrawHudFlash__F12GCS_PickupID(i);
        pickup->collected = 0;
    }
}
