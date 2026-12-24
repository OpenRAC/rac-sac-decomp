/* func_00181F08 -- 124 bytes.
 *
 * A function of the boot executable at 0x00181F08; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Computes the three check bytes of a block of 128 data bytes: one for the bit
 * columns and two for the line numbers of the bytes with odd parity, all
 * stored inverted.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC4FA8.c.
 */

extern const unsigned char D_001CD8F0[256];

void func_00181F08(const unsigned char *data, unsigned char *ecc)
{
    unsigned int line = 0;
    unsigned int inverse_line = 0;
    unsigned int column = 0;
    int i;

    for (i = 0; i < 128; ++i) {
        unsigned int parity = D_001CD8F0[*data++];

        column ^= parity;
        if (parity & 0x80) {
            line ^= i;
            inverse_line ^= ~i;
        }
    }

    ecc[0] = ~column & 0x77;
    ecc[1] = ~inverse_line & 0x7F;
    ecc[2] = ~line & 0x7F;
}
