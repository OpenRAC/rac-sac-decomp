/* GCSHIP_WeaponReset__Fv -- 196 bytes. LEVEL24.REL 0x0FAE10 (2 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x38; 3 of 49 words differ.
 * Everything matches except the order of the zero stores to the adjacent
 * int fields. Retail writes the lowest field first and then ascends. The
 * attempt writes the highest field first, then the lowest, then the middle
 * one. Class: instruction scheduling or store order.
 *
 * Resets the ship's weapon state: clears the ammo counter, resets the
 * player missile troupe, fills a 14-entry float table with i/14 and clears
 * a trailing field.
 *
 * Reopen with the three fields cleared in a different grouping, for
 * instance after the troupe call or as a small array, and check the store
 * order against retail. Do not rely on the enemy reset sibling for the loop
 * form, since that sibling has no authentic one-element loop yet.
 */
typedef struct GCSHIP_Globals {
    char pad_000[0x160];
    unsigned char b160;             /* 0x160 */
    int i164;                       /* 0x164 */
    float table168[14];             /* 0x168 */
    char pad_1A0[0x1E4 - 0x1A0];    /* 0x1A0 player missile troupe */
    int i1E4;                       /* 0x1E4 */
    int i1E8;                       /* 0x1E8 */
    int i1EC;                       /* 0x1EC */
    int i1F0;                       /* 0x1F0 */
} GCSHIP_Globals;

extern GCSHIP_Globals g_gcship;

extern void HUD_SetAmmoCounterAmmount__Fi(int value);
extern void GCS_ResetPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe(void *p);

void GCSHIP_WeaponReset__Fv(void)
{
    char *s0;
    char *s1;
    int i;

    g_gcship.b160 = 1;
    g_gcship.i164 = -1;
    s0 = (char *)&g_gcship + 0x1A0;
    g_gcship.i1E4 = 0;
    s1 = s0;
    g_gcship.i1E8 = 0;
    g_gcship.i1EC = 0;
    HUD_SetAmmoCounterAmmount__Fi(0);
    do {
        GCS_ResetPlayerMissileActorTroupe__FP28GCS_PlayerMissileActorTroupe(s0);
        s0 += 0x3C;
    } while (s0 == s1);
    for (i = 0; i < 14; i++)
        g_gcship.table168[i] = (float)i / 14.0f;
    g_gcship.i1F0 = 0;
}
