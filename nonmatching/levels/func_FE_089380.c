/* func_FE_089380 -- 196 bytes. FE.REL 0x089380 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x46; 1 of 49 words differ.
 * Near miss: an add whose two source registers are swapped in the
 * table-index address calculation. Everything else, including frame and
 * loop structure, matches. Class: operand ordering of a commutative add.
 *
 * Writes four nibble-replicated bytes taken from a short table into the top
 * byte of successive words, keeping the other bits selected by a mask,
 * stepping through rows by a pitch.
 *
 * Reopen with the source index handled through a pointer advanced per row,
 * or the table read through a differently typed pointer, since two
 * spellings of the index did not change which operand comes first; a union
 * of the byte buffer and word is also untried.
 */
extern int DDSLittleShort__Fs(short value);

void func_FE_089380(unsigned int *dst, short *src, int pitch, unsigned int mask)
{
    unsigned char tmp[4];
    unsigned int v;
    int i;
    int j;

    tmp[0] = 0;
    tmp[1] = 0;
    tmp[2] = 0;

    for (i = 0; i < 4; i++) {
        v = (unsigned short)DDSLittleShort__Fs(*(src + i));
        for (j = 3; j >= 0; j--) {
            unsigned int lo = v & 0xF;
            tmp[3] = (unsigned char)(lo | (lo << 4));
            *dst = (*dst & mask) | *(unsigned int *)tmp;
            dst++;
            v >>= 4;
        }
        dst = (unsigned int *)((char *)dst + ((pitch << 2) - 16));
    }
}
