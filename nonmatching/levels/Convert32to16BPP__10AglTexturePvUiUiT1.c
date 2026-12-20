/* Convert32to16BPP__10AglTexturePvUiUiT1 -- 120 bytes. FE.REL 0x086EC8 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1; 2 of 30 words differ.
 * The loop body matches. Only the two argument copies at entry are emitted
 * in the opposite order from retail, so two registers are swapped between
 * the copies; an instruction scheduling and register assignment mismatch at
 * the function entry.
 *
 * Converts rows of four-byte source pixels to 16-bit pixels by keeping the
 * top five bits of the first three bytes and discarding the fourth.
 *
 * Reopen by changing how the source and width parameters are first used
 * (for example computing a row end pointer first, testing width before
 * touching the source, or declaring the parameters as void pointers with
 * casts inside). Whether this changes the entry copy order is untested, so
 * check the diff after each change.
 */
void Convert32to16BPP__10AglTexturePvUiUiT1(unsigned char *src, unsigned int width,
                                            unsigned int height, unsigned short *dst)
{
    unsigned int x;
    unsigned int y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            *dst++ = (src[0] >> 3) | ((src[1] >> 3) << 5) | ((src[2] >> 3) << 10);
            src += 4;
        }
    }
}
