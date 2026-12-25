/* GLOBALVARS_SetDoorClosed__FUi -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a door from the table of open doors.
 */

extern unsigned int D_L01_002535B8[64];

void GLOBALVARS_SetDoorClosed__FUi(unsigned int door)
{
    unsigned int i;

    for (i = 0; i < 64; i++) {
        if (door == D_L01_002535B8[i])
            D_L01_002535B8[i] = 0;
    }
}
