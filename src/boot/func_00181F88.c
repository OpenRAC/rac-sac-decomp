/* func_00181F88 -- 280 bytes.
 *
 * A function of the boot executable at 0x00181F88; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Checks 128 data bytes against three stored check bytes. Returns 0 when they
 * agree, repairs a single wrong data bit and returns -1, returns -2 when only
 * one check bit is wrong and -3 when the error cannot be repaired.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC5028.c.
 */

extern void func_00181F08(const unsigned char *data, unsigned char *ecc);

int func_00181F88(unsigned char *data, const unsigned char *ecc)
{
    unsigned char computed[3];
    int column_high;
    int inverse_line;
    int line;
    int column_pairs;
    int line_pairs;
    int column;
    int wrong_bits;
    int i;

    func_00181F08(data, computed);
    column = ecc[0] ^ computed[0];
    inverse_line = ecc[1] ^ computed[1];
    line = ecc[2] ^ computed[2];
    column_high = column >> 4;
    column_pairs = (column & 0xF) ^ column_high;
    line_pairs = line ^ inverse_line;

    if (line == 0 && inverse_line == 0 && column == 0)
        return 0;
    if (line_pairs == 0x7F && column_pairs == 7) {
        data[line] ^= 1 << column_high;
        return -1;
    }
    wrong_bits = 0;
    for (i = 0; i < 8; i++) {
        wrong_bits += line_pairs & 1;
        line_pairs >>= 1;
    }
    for (i = 0; i < 4; i++) {
        wrong_bits += column_pairs & 1;
        column_pairs >>= 1;
    }
    return wrong_bits == 1 ? -2 : -3;
}
