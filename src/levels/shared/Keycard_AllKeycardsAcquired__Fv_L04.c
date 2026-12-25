/* Keycard_AllKeycardsAcquired__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player holds all three keycards of the level.
 */

extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int index, unsigned char mask);

int Keycard_AllKeycardsAcquired__Fv(void)
{
    return GLOBAL_GetFlag__FUiUc(170, 0xFF) == 7;
}
