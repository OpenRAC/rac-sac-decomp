/* func_0012CF30 -- 340 bytes.
 *
 * Reads the changes of one lossy 8 by 8 block of signed 8-bit values from the
 * bit stream, up to the change with the given number (counted from 0), into a
 * cleared block. Then stores the 64 values in the order of the picture, two at
 * a time.
 */

typedef unsigned int quadword __attribute__((mode(TI)));
typedef union {
    quadword quads[4];
    signed char coefficients[64];
    unsigned short values[32];      /* two neighbours at a time */
} Block;

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} BitReader;

extern void func_0012C518(signed char *coefficients, BitReader *reader, int last_change);

void func_0012CF30(unsigned short *out, BitReader *reader, int last_change)
{
    Block block;

    block.quads[0] = 0;
    block.quads[1] = 0;
    block.quads[2] = 0;
    block.quads[3] = 0;
    func_0012C518(block.coefficients, reader, last_change);
    out[0] = block.values[0];
    out[1] = block.values[2];
    out[2] = block.values[4];
    out[3] = block.values[6];
    out[4] = block.values[1];
    out[5] = block.values[3];
    out[6] = block.values[5];
    out[7] = block.values[7];
    out[8] = block.values[12];
    out[9] = block.values[22];
    out[10] = block.values[8];
    out[11] = block.values[10];
    out[12] = block.values[13];
    out[13] = block.values[23];
    out[14] = block.values[9];
    out[15] = block.values[11];
    out[16] = block.values[14];
    out[17] = block.values[16];
    out[18] = block.values[24];
    out[19] = block.values[26];
    out[20] = block.values[15];
    out[21] = block.values[17];
    out[22] = block.values[25];
    out[23] = block.values[27];
    out[24] = block.values[18];
    out[25] = block.values[20];
    out[26] = block.values[28];
    out[27] = block.values[30];
    out[28] = block.values[19];
    out[29] = block.values[21];
    out[30] = block.values[29];
    out[31] = block.values[31];
}
