/* GCSHIP_WeaponReset__Fv -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the ship's weapons: clears the ammo counter, resets the player's
 * missile troupe and spreads the fourteen phases evenly over 0 to 1.
 */
typedef struct GCS_PlayerMissileActorTroupe {
    char pad_00[0x3C];
} GCS_PlayerMissileActorTroupe;

typedef struct GCSHIP {
    char pad_000[0x160];
    unsigned char unk_160;                      /* 0x160 */
    int unk_164;                                /* 0x164 */
    float phases[14];                           /* 0x168 */
    GCS_PlayerMissileActorTroupe missiles[1];   /* 0x1A0 */
    char pad_1DC[0x08];
    int unk_1E4;                                /* 0x1E4 */
    int unk_1E8;                                /* 0x1E8 */
    int unk_1EC;                                /* 0x1EC */
    int unk_1F0;                                /* 0x1F0 */
} GCSHIP;

extern GCSHIP g_gcship;

extern void HUD_SetAmmoCounterAmmount__Fi(int amount);
extern void GCS_ResetPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe(GCS_PlayerMissileActorTroupe *troupe);

void GCSHIP_WeaponReset__Fv(void)
{
    unsigned int i;
    int j;

    g_gcship.unk_160 = 1;
    g_gcship.unk_164 = -1;
    g_gcship.unk_1E4 = 0;
    g_gcship.unk_1E8 = 0;
    g_gcship.unk_1EC = 0;
    HUD_SetAmmoCounterAmmount__Fi(0);
    for (i = 0; i < 1; i++)
        GCS_ResetPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe(&g_gcship.missiles[i]);
    for (j = 0; j < 14; j++)
        g_gcship.phases[j] = j / 14.0f;
    g_gcship.unk_1F0 = 0;
}
