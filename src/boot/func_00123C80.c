/* func_00123C80 -- 392 bytes.
 *
 * A function of the boot executable at 0x00123C80; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts pairs of pixels from two neighboring lines of planar video to
 * 32-bit pixels. Both lines share the chroma values, which advance after every
 * second column. Returns the column that follows.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAD250.c.
 */

typedef struct {
    unsigned int *out[2];
    const unsigned char *luma[2];
    const unsigned char *cr;
    const unsigned char *cb;
    const unsigned char *alpha[2];
} LineState;

extern LineState D_001B6800;                         /* positions in the output and in the planes */
extern int D_001B6840[4][256];
extern int **D_001B67F0;

unsigned int func_00123C80(int count, unsigned int x)
{
    int left = count;

    do {
        unsigned int *first = D_001B6800.out[0];
        unsigned int *second = D_001B6800.out[1];
        const unsigned char *cr = D_001B6800.cr;
        const unsigned char *cb = D_001B6800.cb;
        int red = D_001B6840[0][*cr];
        int green = D_001B6840[2][*cr] + D_001B6840[1][*cb];
        int blue = D_001B6840[3][*cb];
        int *luma = D_001B67F0[*D_001B6800.luma[0]++];

        x++;
        *first = (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        luma = D_001B67F0[*D_001B6800.luma[1]++];
        *second = (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        D_001B6800.out[0] = first + 1;
        D_001B6800.out[1] = second + 1;
        if ((x & 1) == 0) {
            D_001B6800.cr = cr + 1;
            D_001B6800.cb = cb + 1;
        }
    } while (--left);
    return x;
}
