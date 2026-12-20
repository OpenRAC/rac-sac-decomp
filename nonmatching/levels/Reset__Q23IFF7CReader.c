/* Reset__Q23IFF7CReader -- 116 bytes. FE.REL 0x0A2C80 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x2C; 1 of 29 words differ.
 * A single immediate differs: retail loads 0x13 into a register and
 * decrements it at run time in a countdown loop, while the compiler folds
 * that decrement and loads 0x12. This is constant folding of the loop
 * counter.
 *
 * Clears the reader's count, allocates a 0xF8-byte block, writes two
 * terminating words into it, and stores the block pointer.
 *
 * Reopen with the countdown loop expressed over a volatile-free but
 * non-foldable form, such as a loop that actually uses the counter as an
 * index or a decrement placed inside the loop condition, so the compiler
 * cannot fold the pre-decrement.
 */
struct IFFReader {
    int *block;                     /* 0x0 */
    int count;                      /* 0x4 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);

void Reset__Q23IFF7CReader(struct IFFReader *self)
{
    int *block;
    int i;

    self->count = 0;
    block = _Alloc__6ApeMemUi10ApeMemPooli(0xF8, 0, 16);
    i = 0x13;
    i--;
    while (i != -1) {
        i--;
    }
    block[0] = 0x14;
    block[1] = -1;
    self->block = block;
}
