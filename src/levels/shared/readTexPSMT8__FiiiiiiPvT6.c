/* readTexPSMT8__FiiiiiiPvT6 -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a rectangle of 8-bit texels from an image of the GS memory, in the page,
 * block and column order of the PSMT8 format.
 *
 * Adapted from OpenRAC/rac5-sm-decomp src/boot/writeTexPSMT8__FiiiiiiPv.c (the same
 * walk, with the copy in the other direction).
 */

extern int block8[];
extern int columnWord8[2][64];
extern int columnByte8[];

void readTexPSMT8__FiiiiiiPvT6(int sbp, int sbw, int ssax, int ssay, int rrw, int rrh, void *data, void *gsmem)
{
    unsigned char *dst = data;
    unsigned int *words = gsmem;
    int startBlockPos = sbp * 64;
    int x, y;

    sbw >>= 1;
    for (y = ssay; y < ssay + rrh; y++) {
        for (x = ssax; x < ssax + rrw; x++) {
            int pageX = x / 128;
            int pageY = y / 64;
            int page = pageX + pageY * sbw;
            int px = x - pageX * 128;
            int py = y - pageY * 64;
            int blockX = px / 16;
            int blockY = py / 16;
            int block = block8[blockX + blockY * 8];
            int bx = px - blockX * 16;
            int by = py - blockY * 16;
            int column = by / 4;
            int cy = by - column * 4;
            int cw = columnWord8[column & 1][bx + cy * 16];
            int cb = columnByte8[bx + cy * 16];
            unsigned char *src = (unsigned char *)&words[startBlockPos + page * 2048 + block * 64 + column * 16 + cw];

            *dst = src[cb];
            dst++;
        }
    }
}
