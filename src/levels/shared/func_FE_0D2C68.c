/* func_FE_0D2C68 -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01EC4FA8.c (commit 3470a58cb).
 */

/*
 * Computes a three-byte ECC over 128 data bytes with the pinned byte-indexed
 * parity table.
 * The parity table provides both column parity and the row selection bit.
 * The output preserves the original order of the three parity bytes.
 */
extern const unsigned char D_FE_0010A910[256];

void func_FE_0D2C68(const unsigned char *data, unsigned char *ecc)
{
    unsigned int line = 0;
    unsigned int inverse_line = 0;
    unsigned int column = 0;
    int i;

    for (i = 0; i < 128; ++i) {
        unsigned int parity = D_FE_0010A910[*data++];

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
