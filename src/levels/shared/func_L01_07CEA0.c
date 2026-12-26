/* func_L01_07CEA0 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a 0x100-byte page from the free list of the pool and raises the use count of its block.
 * When the list is empty it takes a new block, asks the larger page pool for a 0x200-byte page,
 * splits it into two pages, links the second one into the free list and returns the first.
 *
 * The pool of this size has two pages, so the loop that links the pages between the first and the
 * last never runs and the compiler removes it. The retail code shows it only in the order of two
 * instructions around its place.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/24_treehouse/LEVEL_24_0911F8.c.
 */

typedef unsigned int u32;

#define PAGE_COUNT 2
#define PAGE_BYTES 0x100
#define PAGE_WORDS 4
#define BLOCK_WORDS (1 + PAGE_COUNT * PAGE_WORDS + 2)
#define BLOCK_NEXT (BLOCK_WORDS - 2)
#define BLOCK_USED (BLOCK_WORDS - 1)

extern int D_L01_003223DC[];
extern int *func_L01_07CCB0(int *owner);

int *func_L01_07CEA0(int *owner)
{
    int *node = (int *)owner[2];
    int *result;
    int *block;

    if (node == owner + 1) {
        int *last;
        int *current;
        int *previous = node;
        int *page;
        int address;

        block = (int *)owner[0];
        owner[0] = block[BLOCK_NEXT];
        page = func_L01_07CCB0(D_L01_003223DC);
        block[0] = (int)page;
        result = block + 1;
        current = result + PAGE_WORDS;
        last = result + (PAGE_COUNT - 1) * PAGE_WORDS;
        address = page[2];
        result[2] = address;
        address += PAGE_BYTES;

        while (current != last) {
            current[0] = (int)previous;
            current[2] = address;
            current[1] = (int)(current + PAGE_WORDS);
            previous = current;
            current += PAGE_WORDS;
            address += PAGE_BYTES;
        }
        current[0] = (int)previous;
        current[1] = owner[2];
        current[2] = address;
        *(int *)owner[2] = (int)current;
        owner[2] = (int)current;
        block[BLOCK_USED] = 1;
    } else {
        u32 base;

        result = node;
        *(int *)(result[0] + 4) = result[1];
        *(int *)result[1] = result[0];
        base = (u32)owner[3];
        block = (int *)((((u32)result - base) / (BLOCK_WORDS * 4)) * (BLOCK_WORDS * 4) + base);
        block[BLOCK_USED]++;
    }
    return result;
}
