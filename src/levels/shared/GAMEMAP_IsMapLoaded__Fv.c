/* GAMEMAP_IsMapLoaded__Fv -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns 1 when both handles of chunk 4 are set and the second table address
 * is not -1. The last test compares the address of a table and is always
 * true; the retail code performs it.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_0A6958.c.
 */

typedef struct {
    unsigned char pad[0x320];
    int h;
    int h2;
    unsigned char rest[0x10000 - 0x328];
} Chunk;

extern Chunk GAMEMAP_g_Memory[];
extern char D_FE_00164FA0[];

long long GAMEMAP_IsMapLoaded__Fv(void)
{
    long long result = 0;
    int t;

    if (GAMEMAP_g_Memory[4].h != -1) {
        if (GAMEMAP_g_Memory[4].h2 != -1) {
            t = (int)D_FE_00164FA0 != -1;
            result = t;
        }
    }
    return result;
}
