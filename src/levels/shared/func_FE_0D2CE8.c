/* func_FE_0D2CE8 -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Checks 128 bytes of data against their three ECC bytes and repairs a single
 * wrong bit. Returns 0 when nothing is wrong, -1 when a bit was repaired, -2 when
 * only the ECC is wrong and -3 when the data cannot be repaired.
 */

extern void func_FE_0D2C68(const unsigned char *data, unsigned char *ecc);

int func_FE_0D2CE8(unsigned char *data, const unsigned char *ecc)
{
    unsigned char check[3];
    int parity;
    int column;
    int inverse_line;
    int line;
    int bit;
    int lines;
    int count;
    int i;

    func_FE_0D2C68(data, check);
    column = ecc[0] ^ check[0];
    inverse_line = ecc[1] ^ check[1];
    line = ecc[2] ^ check[2];
    bit = column >> 4;
    parity = (column & 0xF) ^ bit;
    lines = line ^ inverse_line;
    if (line == 0 && inverse_line == 0 && column == 0) {
        return 0;
    }
    if (lines == 0x7F && parity == 7) {
        data[line] ^= 1 << bit;
        return -1;
    }
    count = 0;
    for (i = 0; i < 8; i++) {
        count += lines & 1;
        lines >>= 1;
    }
    for (i = 0; i < 4; i++) {
        count += parity & 1;
        parity >>= 1;
    }
    if (count == 1) {
        return -2;
    }
    return -3;
}
