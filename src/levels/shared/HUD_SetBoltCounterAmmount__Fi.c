/* HUD_SetBoltCounterAmmount__Fi -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stores the bolt count shown by the counter and starts its highlight when a
 * count already on display changes.
 */

extern int HUD_g_BoltCounterAmmount;
extern float D_L01_0025CE58;

void HUD_SetBoltCounterAmmount__Fi(int amount)
{
    if (HUD_g_BoltCounterAmmount != 0 && HUD_g_BoltCounterAmmount != amount && D_L01_0025CE58 == 0.0f) {
        D_L01_0025CE58 = 1.0f;
    }
    HUD_g_BoltCounterAmmount = amount;
}
