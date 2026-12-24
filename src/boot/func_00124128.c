/* func_00124128 -- 356 bytes.
 *
 * A function of the boot executable at 0x00124128; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts one line of planar video to 16-bit pixels. For each pixel it adds
 * the color parts from the chroma tables to the brightness value and combines
 * three table entries that are already limited and shifted. The chroma
 * positions advance after every second column.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAD6F8.c.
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

void func_00124128(unsigned int x, int count)
{
    while (count--) {
        const unsigned char *cr = D_001B6800.cr;
        const unsigned char *cb = D_001B6800.cb;
        int red = D_001B6840[0][*cr];
        int green = D_001B6840[2][*cr] + D_001B6840[1][*cb];
        int blue = D_001B6840[3][*cb];
        int luma = D_001B67E0[*D_001B6800.luma[0]++];
        unsigned short *out = D_001B6800.out[0];

        x++;
        *out = D_001B67E4[256 + red + luma] | D_001B67E8[256 + green + luma] | D_001B67EC[256 + blue + luma];
        D_001B6800.out[0] = out + 1;
        if ((x & 1) == 0) {
            D_001B6800.cr = cr + 1;
            D_001B6800.cb = cb + 1;
        }
    }
}
