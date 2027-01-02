/* LEVEL_AwardUncollectedBolts__Fv -- 100 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Gives the player the bolts that were spawned but never picked up, shows the
 * bolt counter for them, and clears both counts.
 */

typedef struct GlobalVars {
    char pad_0000[0xEC8];
    unsigned int bolts;             /* 0xEC8 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned int G_nBoltsCollected;
extern unsigned int G_nBoltsSpawned;

extern void HUD_ShowBoltCounter__Fi(int frames);

void LEVEL_AwardUncollectedBolts__Fv(void)
{
    if (G_nBoltsCollected < G_nBoltsSpawned) {
        pGV->bolts += G_nBoltsSpawned - G_nBoltsCollected;
        HUD_ShowBoltCounter__Fi(75);
    }
    G_nBoltsCollected = 0;
    G_nBoltsSpawned = 0;
}
