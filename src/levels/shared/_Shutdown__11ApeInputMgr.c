/* _Shutdown__11ApeInputMgr -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Closes the pad shell and reports success.
 */

extern void shellPadClose(int mode);

int _Shutdown__11ApeInputMgr(void *self)
{
    shellPadClose(1);
    return 1;
}
