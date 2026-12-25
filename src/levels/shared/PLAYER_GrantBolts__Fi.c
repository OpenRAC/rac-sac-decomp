/* PLAYER_GrantBolts__Fi -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the player bolts, twice as many while cheat 5 is active, shows the bolt
 * counter for 90 frames and adds the plain amount to the running total.
 */

typedef struct {
    char pad_000[0xEC8];
    int bolts; /* 0xEC8 */
} GlobalVars;

extern GlobalVars *pGV;
extern int G_nBoltsCollected;

extern int CHEAT_IsActive__FUi(unsigned int cheat);
extern void HUD_ShowBoltCounter__Fi(int frames);

void PLAYER_GrantBolts__Fi(int amount)
{
    if (CHEAT_IsActive__FUi(5)) {
        pGV->bolts += amount * 2;
    } else {
        pGV->bolts += amount;
    }
    HUD_ShowBoltCounter__Fi(90);
    G_nBoltsCollected += amount;
}
