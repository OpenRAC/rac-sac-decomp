/* GLOBALVARS_GetFoundTitaniumBoltCount__FUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the found titanium bolt flag bits for a planet, using a per-planet size table.
 */

extern const unsigned int D_FE_001154B8[];
extern int GLOBAL_GetFlagBit__FUiUc(unsigned int a, unsigned char b);

int GLOBALVARS_GetFoundTitaniumBoltCount__FUi(unsigned int n) {
    unsigned int count;
    unsigned int x0;
    unsigned int x;
    unsigned int arg;

    n = n - 1;
    count = 0;
    x0 = (n & 1) << 2;
    arg = (n >> 1) + 0x28;
    for (x = x0; x < x0 + D_FE_001154B8[n]; x++) {
        if (GLOBAL_GetFlagBit__FUiUc(arg, x & 0xFF)) {
            count++;
        }
    }
    return count;
}
