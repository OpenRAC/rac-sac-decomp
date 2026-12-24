/* func_00124600 -- 536 bytes.
 *
 * A function of the boot executable at 0x00124600; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts pairs of pixels from two neighboring lines of planar video with an
 * alpha plane to 16-bit pixels, with the top bit of the alpha byte in bit 15.
 * Both lines share the chroma values, which advance after every second column.
 * Returns the column that follows.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EADBD0.c.
 */
typedef struct {
    unsigned short *out[2];
    const unsigned char *luma[2];
    const unsigned char *cr;
    const unsigned char *cb;
    const unsigned char *alpha[2];
} LineState;

extern LineState D_001B6800;                         /* positions in the output and in the planes */
extern int D_001B6840[4][256];
extern int *D_001B67E0;
extern int *D_001B67E4;
extern int *D_001B67E8;
extern int *D_001B67EC;

unsigned int func_00124600(int count, unsigned int x)
{
    int left = count;

    do {
        const unsigned char *cr = D_001B6800.cr;
        const unsigned char *cb = D_001B6800.cb;
        int red = D_001B6840[0][*cr];
        int green = D_001B6840[2][*cr] + D_001B6840[1][*cb];
        int blue = D_001B6840[3][*cb];
        int luma = D_001B67E0[*D_001B6800.luma[0]++];
        unsigned short *first = D_001B6800.out[0];
        unsigned short *second = D_001B6800.out[1];

        *first = D_001B67E4[256 + red + luma] | D_001B67E8[256 + green + luma] | D_001B67EC[256 + blue + luma]
            | ((*D_001B6800.alpha[0]++ & 0x80) << 8);
        luma = D_001B67E0[*D_001B6800.luma[1]++];
        *second = D_001B67E4[256 + red + luma] | D_001B67E8[256 + green + luma] | D_001B67EC[256 + blue + luma]
            | ((*D_001B6800.alpha[1]++ & 0x80) << 8);
        D_001B6800.out[0] = first + 1;
        D_001B6800.out[1] = second + 1;
        x++;
        if ((x & 1) == 0) {
            D_001B6800.cr = cr + 1;
            D_001B6800.cb = cb + 1;
        }
    } while (--left);
    return x;
}
