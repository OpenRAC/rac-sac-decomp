/* Calc__8ApeCRC32PCvUi -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Computes the CRC-32 of a memory block, one byte at a time.
 */
extern unsigned int Calc__8ApeCRC32UcUi(unsigned char value, unsigned int crc);

unsigned int Calc__8ApeCRC32PCvUi(const void *data, unsigned int size)
{
    unsigned int crc = 0xFFFFFFFF;
    const unsigned char *bytes = data;
    unsigned int i;

    for (i = 0; i < size; i++) {
        crc = Calc__8ApeCRC32UcUi(*bytes++, crc);
    }
    return ~crc;
}
