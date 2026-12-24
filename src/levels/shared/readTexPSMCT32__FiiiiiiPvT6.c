/* readTexPSMCT32__FiiiiiiPvT6 -- 408 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a rectangle of 32-bit pixels out of a software image of the graphics
 * memory, stored as swizzled pages, blocks and columns, into a linear buffer.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/readTexPSMCT32__FiiiiiiPv.c.
 */

extern int block32[];
extern int columnWord32[];

void readTexPSMCT32__FiiiiiiPvT6(int dbp, int dbw, int dsax, int dsay, int rrw, int rrh, void *data, void *image) {
    unsigned int *dst = (unsigned int *)data;
    unsigned int *gsmem = (unsigned int *)image;
    int startBlockPos = dbp * 64;
    int x;
    int y;

    for (y = dsay; y < dsay + rrh; y++) {
        for (x = dsax; x < dsax + rrw; x++) {
            int pageX = x / 64;
            int pageY = y / 32;
            int page = pageX + pageY * dbw;
            int px = x - pageX * 64;
            int py = y - pageY * 32;
            int blockX = px / 8;
            int blockY = py / 8;
            int block = block32[blockX + blockY * 8];
            int bx = px - blockX * 8;
            int by = py - blockY * 8;
            int column = by / 2;
            int cy = by - column * 2;
            int cw = columnWord32[bx + cy * 8];

            *dst = gsmem[startBlockPos + page * 2048 + block * 64 + column * 16 + cw];
            dst++;
        }
    }
}
