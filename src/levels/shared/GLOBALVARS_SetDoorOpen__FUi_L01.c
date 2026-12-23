/* GLOBALVARS_SetDoorOpen__FUi -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Remembers a door as open: stores its id in the first free slot of the
 * 64-entry list, unless the list already holds it.
 */

extern unsigned int D_L01_002535B8[64];

void GLOBALVARS_SetDoorOpen__FUi(unsigned int door)
{
    unsigned int i, j;

    for (i = 0; i < 64; i++) {
        if (door == D_L01_002535B8[i]) {
            return;
        }
    }
    for (j = 0; j < 64; j++) {
        if (D_L01_002535B8[j] == 0) {
            D_L01_002535B8[j] = door;
            return;
        }
    }
}
