/* Calc__8ApeCRC32PCvUi -- 108 bytes. FE.REL 0x09E908 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x16; 7 of 27 words differ.
 * The loop is identical in shape, but the byte pointer and the loop counter
 * occupy swapped saved registers compared with retail, so the initial
 * copies, the load, both increments and the compare use the opposite
 * register in each pair. Mismatch class: register allocation of the loop
 * induction variables.
 *
 * Computes a CRC-32 over a byte buffer, starting from all ones, feeding
 * each byte to the per-byte routine, and returning the inverted result.
 *
 * Reopen with a plain do-while over the count in place of the for(;;) loop
 * with its break, which may change the order in which the byte pointer and
 * the counter become live.
 */
extern unsigned int Calc__8ApeCRC32UcUi(unsigned char value, unsigned int crc);

unsigned int Calc__8ApeCRC32PCvUi(const void *data, unsigned int size)
{
    const unsigned char *bytes;
    unsigned int crc;
    unsigned int i;

    crc = 0xFFFFFFFF;
    i = 0;
    bytes = data;
    if (size != 0) {
        for (;;) {
            crc = Calc__8ApeCRC32UcUi(*bytes++, crc);
            i++;
            if (!(i < size)) {
                break;
            }
        }
    }
    return ~crc;
}
