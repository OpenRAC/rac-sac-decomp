/* func_0011DD88 -- 40 bytes.
 *
 * A function of the boot executable at 0x0011DD88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Suspends the background read callback of a movie file reader.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EA7398.c.
 */

struct BinkIO {
    unsigned char fields00[0x104];
    unsigned char callback[0x40];
};

extern int D_001B2D2C;
extern void func_00122000(int handler, void *callback);

void func_0011DD88(struct BinkIO *io)
{
    func_00122000(D_001B2D2C, io->callback);
}
