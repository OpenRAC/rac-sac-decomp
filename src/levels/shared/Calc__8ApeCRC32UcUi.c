/* Extend the running CRC by one byte using the lookup table. */

extern const unsigned int D_FE_10A080[];

unsigned int Calc__8ApeCRC32UcUi(unsigned char value, unsigned int crc)
{
    return (crc >> 8) ^ D_FE_10A080[(crc ^ value) & 0xFFU];
}
