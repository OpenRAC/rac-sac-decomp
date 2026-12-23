/* LWMODEL_ReserveMemory__FUi -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the reserved size to the given value while the reservation is still
 * open.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/CORE/Lightweight/LW_Model/LEVEL_01_0358A8.c.
 */

extern unsigned char g_lwmodel[];

void LWMODEL_ReserveMemory__FUi(int value)
{
    if (g_lwmodel[0x18] == 0) {
        int *current = (int *)(g_lwmodel + 8);
        int previous = *current;
        if (previous <= value)
            previous = value;
        *current = previous;
    }
}
