/* Siren_Deactivate__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns off the siren's active flag. If the moby is still flashing, its
 * flash is stopped first.
 */

extern int MobyColor_IsFlashing__FP4Moby(char *moby);
extern void MobyColor_StopFlash__FP4Moby(char *moby);

void Siren_Deactivate__FP4Moby(char *moby)
{
    unsigned char *flags = (unsigned char *)moby;

    if (flags[0x45] != 0) {
        if (MobyColor_IsFlashing__FP4Moby(moby)) {
            MobyColor_StopFlash__FP4Moby(moby);
        }
        flags[0x45] = 0;
    }
}
