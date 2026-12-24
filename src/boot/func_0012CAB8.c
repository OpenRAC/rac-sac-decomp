/* func_0012CAB8 -- 1144 bytes.
 *
 * A function of the boot executable at 0x0012CAB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Decodes one 8 by 8 lossy difference block from the bit reader and adds it to
 * the motion prediction. The block is cleared, filled by func_0012C518, and
 * each of its 64 signed values is added to the matching byte of the 64-byte
 * prediction in the block's own scan order. The results go to eight picture
 * rows that lie one pitch apart.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/ReadBPLossyWithMotion.c.
 */

typedef unsigned int quadword __attribute__((mode(TI)));

typedef union {
    quadword quads[4];
    signed char values[64];
} ResidualBlock;

typedef struct {
    unsigned int bits;
    const unsigned int *next;
    unsigned int remaining;
} BitReader;

extern void func_0012C518(signed char *coefficients, BitReader *reader, int last_change);

void func_0012CAB8(unsigned char *dest, int pitch, BitReader *reader, int last_change,
                           const unsigned char *motion)
{
    ResidualBlock block;
    unsigned char *row;

    block.quads[0] = 0;
    block.quads[1] = 0;
    block.quads[2] = 0;
    block.quads[3] = 0;
    func_0012C518(block.values, reader, last_change);
    dest[0] = block.values[0] + motion[0];
    dest[1] = block.values[1] + motion[1];
    dest[2] = block.values[4] + motion[2];
    dest[3] = block.values[5] + motion[3];
    dest[4] = block.values[8] + motion[4];
    dest[5] = block.values[9] + motion[5];
    dest[6] = block.values[12] + motion[6];
    dest[7] = block.values[13] + motion[7];
    row = dest + pitch;
    row[0] = block.values[2] + motion[8];
    row[1] = block.values[3] + motion[9];
    row[2] = block.values[6] + motion[10];
    row[3] = block.values[7] + motion[11];
    row[4] = block.values[10] + motion[12];
    row[5] = block.values[11] + motion[13];
    row[6] = block.values[14] + motion[14];
    row[7] = block.values[15] + motion[15];
    row += pitch;
    row[0] = block.values[24] + motion[16];
    row[1] = block.values[25] + motion[17];
    row[2] = block.values[44] + motion[18];
    row[3] = block.values[45] + motion[19];
    row[4] = block.values[16] + motion[20];
    row[5] = block.values[17] + motion[21];
    row[6] = block.values[20] + motion[22];
    row[7] = block.values[21] + motion[23];
    row += pitch;
    row[0] = block.values[26] + motion[24];
    row[1] = block.values[27] + motion[25];
    row[2] = block.values[46] + motion[26];
    row[3] = block.values[47] + motion[27];
    row[4] = block.values[18] + motion[28];
    row[5] = block.values[19] + motion[29];
    row[6] = block.values[22] + motion[30];
    row[7] = block.values[23] + motion[31];
    row += pitch;
    row[0] = block.values[28] + motion[32];
    row[1] = block.values[29] + motion[33];
    row[2] = block.values[32] + motion[34];
    row[3] = block.values[33] + motion[35];
    row[4] = block.values[48] + motion[36];
    row[5] = block.values[49] + motion[37];
    row[6] = block.values[52] + motion[38];
    row[7] = block.values[53] + motion[39];
    row += pitch;
    row[0] = block.values[30] + motion[40];
    row[1] = block.values[31] + motion[41];
    row[2] = block.values[34] + motion[42];
    row[3] = block.values[35] + motion[43];
    row[4] = block.values[50] + motion[44];
    row[5] = block.values[51] + motion[45];
    row[6] = block.values[54] + motion[46];
    row[7] = block.values[55] + motion[47];
    row += pitch;
    row[0] = block.values[36] + motion[48];
    row[1] = block.values[37] + motion[49];
    row[2] = block.values[40] + motion[50];
    row[3] = block.values[41] + motion[51];
    row[4] = block.values[56] + motion[52];
    row[5] = block.values[57] + motion[53];
    row[6] = block.values[60] + motion[54];
    row[7] = block.values[61] + motion[55];
    row += pitch;
    row[0] = block.values[38] + motion[56];
    row[1] = block.values[39] + motion[57];
    row[2] = block.values[42] + motion[58];
    row[3] = block.values[43] + motion[59];
    row[4] = block.values[58] + motion[60];
    row[5] = block.values[59] + motion[61];
    row[6] = block.values[62] + motion[62];
    row[7] = block.values[63] + motion[63];
}
