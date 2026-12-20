/* apePs2MemFullAllocAndFree__Fv -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Measures the largest block that can be allocated above the end of the
 * program image, trying the upper RAM limit first and the lower one when
 * that fails. The probe block is freed again and the usable size returned.
 */

extern char _end[];
extern char _stack_size[];
extern void *malloc(unsigned int size);
extern void free(void *ptr);

unsigned int apePs2MemFullAllocAndFree__Fv(void)
{
    unsigned int base;
    unsigned int size;
    void *block;

    base = (unsigned int)_end + ((unsigned int)_stack_size + 0x1000);
    size = 0x07FFF000 - base;
    block = malloc(size - 0x10);
    if (block == 0) {
        size = 0x01FFF000 - base;
        block = malloc(size - 0x10);
    }
    free(block);
    return size - 0x10;
}
