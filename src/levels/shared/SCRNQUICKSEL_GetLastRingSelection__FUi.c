/* SCRNQUICKSEL_GetLastRingSelection__FUi -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the last selection made on the given quick-select ring; only ring 4
 * remembers one, the others give -1.
 */

extern int D_L01_003A925C;

int SCRNQUICKSEL_GetLastRingSelection__FUi(unsigned int ring)
{
    if (ring == 4) {
        return D_L01_003A925C;
    }
    return -1;
}
