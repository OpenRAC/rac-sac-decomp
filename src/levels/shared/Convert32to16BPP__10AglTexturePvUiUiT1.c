/* Convert32to16BPP__10AglTexturePvUiUiT1 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts an image of 32-bit texels to 16-bit texels with five bits per colour.
 */

void Convert32to16BPP__10AglTexturePvUiUiT1(void *source, unsigned int width, unsigned int height,
                                            void *dest)
{
    unsigned char *in = source;
    unsigned short *out = dest;
    unsigned int x;
    unsigned int y;

    for (y = 0; y < height; y++) {
        for (x = 0; x < width; x++) {
            *out++ = (in[0] >> 3) | ((in[1] >> 3) << 5) | ((in[2] >> 3) << 10);
            in += 4;
        }
    }
}
