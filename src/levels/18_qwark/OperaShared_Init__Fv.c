/* OperaShared_Init__Fv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Marks the data shared by the opera enemies as ready, once.
 */

extern unsigned char D_L18_00214F98;

void OperaShared_Init__Fv(void)
{
    if (!D_L18_00214F98) {
        D_L18_00214F98 = 1;
    }
}
