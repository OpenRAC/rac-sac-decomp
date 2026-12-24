/* func_00123F50 -- 468 bytes.
 *
 * A function of the boot executable at 0x00123F50; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts pairs of pixels from two neighboring lines of planar video with an
 * alpha plane to 32-bit pixels, with the alpha byte in the top eight bits.
 * Returns the column that follows.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAD520.c.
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

unsigned int func_00123F50(int count, unsigned int x)
{
    int left = count;

    do {
        const unsigned char *cr = D_001B6800.cr;
        const unsigned char *cb = D_001B6800.cb;
        int red = D_001B6840[0][*cr];
        int green = D_001B6840[2][*cr] + D_001B6840[1][*cb];
        int blue = D_001B6840[3][*cb];
        unsigned int *first = D_001B6800.out[0];
        unsigned int *second = D_001B6800.out[1];
        int *luma = D_001B67F0[*D_001B6800.luma[0]++];

        x++;
        *first = (*D_001B6800.alpha[0]++ << 24) | (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        luma = D_001B67F0[*D_001B6800.luma[1]++];
        *second = (*D_001B6800.alpha[1]++ << 24) | (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        D_001B6800.out[0] = first + 1;
        D_001B6800.out[1] = second + 1;
        if ((x & 1) == 0) {
            D_001B6800.cr = cr + 1;
            D_001B6800.cb = cb + 1;
        }
    } while (--left);
    return x;
}
