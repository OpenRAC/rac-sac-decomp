/* Alert_CheckDetectArea__FP4Moby -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forward the operation to the existing handler.
 * Returns whether the target is inside the detection area.
 */

extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(int, unsigned long long);

int Alert_CheckDetectArea__FP4Moby(int argument1)
{
    return ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(0, (long)**(int **)(argument1 + 0x54));
}
