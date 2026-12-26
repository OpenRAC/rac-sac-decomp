/* writeTexPSMT4__FiiiiiiPvT6 -- 584 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes a rectangle of 4-bit pixels into an image of the video memory laid out as the
 * graphics chip keeps it. The pixels come packed two per byte with the low half first. The
 * buffer width is halved because its pages are twice as wide in this format.
 *
 * Ported from OpenRAC/rac5-sm-decomp, src/boot/writeTexPSMT4__FiiiiiiPv.c.
 */

extern int block4[];
extern int columnWord4[2][128];
extern int columnByte4[];

void writeTexPSMT4__FiiiiiiPvT6(int dbp, int dbw, int dsax, int dsay, int rrw, int rrh, void *data, void *memory)
{
    unsigned char *src = data;
    unsigned int *words = memory;
    int startBlockPos = dbp * 64;
    int odd = 0;
    int x, y;

    dbw >>= 1;
    for (y = dsay; y < dsay + rrh; y++) {
        for (x = dsax; x < dsax + rrw; x++) {
            int pageX = x / 128;
            int pageY = y / 128;
            int page = pageX + pageY * dbw;
            int px = x - pageX * 128;
            int py = y - pageY * 128;
            int blockX = px / 32;
            int blockY = py / 16;
            int block = block4[blockX + blockY * 4];
            int bx = px - blockX * 32;
            int by = py - blockY * 16;
            int column = by / 4;
            int cy = by - column * 4;
            int cw = columnWord4[column & 1][bx + cy * 32];
            int cb = columnByte4[bx + cy * 32];
            unsigned char *dst = (unsigned char *)&words[startBlockPos + page * 2048 + block * 64 + column * 16 + cw];

            if (cb & 1) {
                if (odd) {
                    dst[cb >> 1] = (dst[cb >> 1] & 0x0F) | (*src & 0xF0);
                } else {
                    dst[cb >> 1] = (dst[cb >> 1] & 0x0F) | ((*src << 4) & 0xF0);
                }
            } else {
                if (odd) {
                    dst[cb >> 1] = (dst[cb >> 1] & 0xF0) | (*src >> 4);
                } else {
                    dst[cb >> 1] = (dst[cb >> 1] & 0xF0) | (*src & 0x0F);
                }
            }
            if (odd) {
                src++;
            }
            odd ^= 1;
        }
    }
}
