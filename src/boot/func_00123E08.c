/* func_00123E08 -- 328 bytes.
 *
 * A function of the boot executable at 0x00123E08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Converts one line of planar video with an alpha plane to 32-bit pixels.
 * Works like the opaque version and puts the alpha byte into the top eight
 * bits.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EAD3D8.c.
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

void func_00123E08(unsigned int x, int count)
{
    while (count--) {
        unsigned int *out = D_001B6800.out[0];
        const unsigned char *cr = D_001B6800.cr;
        const unsigned char *cb = D_001B6800.cb;
        int red = D_001B6840[0][*cr];
        int green = D_001B6840[2][*cr] + D_001B6840[1][*cb];
        int blue = D_001B6840[3][*cb];
        int *luma = D_001B67F0[*D_001B6800.luma[0]++];

        *out = (*D_001B6800.alpha[0]++ << 24) | (luma[blue] << 16) | (luma[green] << 8) | luma[red];
        D_001B6800.out[0] = out + 1;
        x++;
        if ((x & 1) == 0) {
            D_001B6800.cr = cr + 1;
            D_001B6800.cb = cb + 1;
        }
    }
}
