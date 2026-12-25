/* func_0011DDB0 -- 40 bytes.
 *
 * A function of the boot executable at 0x0011DDB0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Tries to suspend the background read callback of a movie file reader and
 * returns the result of the attempt.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA73C0.c.
 */

struct BinkIO {
    unsigned char fields00[0x104];
    unsigned char callback[0x40];
};

extern int D_001B2D2C;
extern int func_00121FF8(int handler, void *callback);

int func_0011DDB0(struct BinkIO *io)
{
    return func_00121FF8(D_001B2D2C, io->callback);
}
