/* _Initialize__11ApeInputMgr -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the pad shell and reports success.
 */

extern void shellPadInit(int mode);

int _Initialize__11ApeInputMgr(void *self)
{
    shellPadInit(1);
    return 1;
}
