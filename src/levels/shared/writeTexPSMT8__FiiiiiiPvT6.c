/* writeTexPSMT8__FiiiiiiPvT6 -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a rectangle of 8-bit texels into an image of the GS memory, in the page,
 * block and column order of the PSMT8 format.
 */

extern int block8[];
extern int columnWord8[2][64];
extern int columnByte8[];

void writeTexPSMT8__FiiiiiiPvT6(int dbp, int dbw, int dsax, int dsay, int rrw, int rrh, void *data, void *gsmem)
{
    unsigned char *src = data;
    unsigned int *words = gsmem;
    int startBlockPos = dbp * 64;
    int x, y;

    dbw >>= 1;
    for (y = dsay; y < dsay + rrh; y++) {
        for (x = dsax; x < dsax + rrw; x++) {
            int pageX = x / 128;
            int pageY = y / 64;
            int page = pageX + pageY * dbw;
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
            unsigned char *dst = (unsigned char *)&words[startBlockPos + page * 2048 + block * 64 + column * 16 + cw];

            dst[cb] = *src;
            src++;
        }
    }
}
