/* func_001820A0 -- 132 bytes.
 *
 * A function of the boot executable at 0x001820A0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks and repairs a buffer in blocks of 128 bytes, each with three check
 * bytes. Stops at the first block that reports an error, repaired or not, and
 * returns its negative code. Returns 0 when all blocks agree.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5140.c.
 */

extern int func_00181F88(unsigned char *data, const unsigned char *ecc);

int func_001820A0(int bytes, unsigned char *data, const unsigned char *ecc)
{
    int blocks = bytes / 128;
    int i;

    for (i = 0; i < blocks; ++i) {
        int result = func_00181F88(data, ecc);

        if (result < 0)
            return result;
        data += 128;
        ecc += 3;
    }
    return 0;
}
