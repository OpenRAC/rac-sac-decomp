/* func_L01_07CCB0 -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a page from the pool's free list and raises the use count of its
 * block. When the list is empty, takes a new block and a backing buffer from
 * the global pool, links the other seven pages into the list and returns the
 * first.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/boot/func_01E7B8A8.c.
 */

typedef unsigned int u32;

extern int *D_L01_003223D0;

int *func_L01_07CCB0(int *owner)
{
    int *node = (int *)owner[2];
    int *result;
    int *block;

    if (node == owner + 1) {
        int *last;
        int *current;
        int *previous = node;
        int *pool;
        int address;

        block = (int *)owner[0];
        last = block + 0x1D;
        current = block + 5;
        result = block + 1;
        owner[0] = block[0x21];
        pool = D_L01_003223D0;
        D_L01_003223D0 = (int *)pool[1];
        block[0] = (int)pool;
        address = pool[2];
        result[2] = address;
        address += 0x200;

        while (current != last) {
            current[0] = (int)previous;
            current[2] = address;
            current[1] = (int)(current + 4);
            previous = current;
            current += 4;
            address += 0x200;
        }
        current[0] = (int)previous;
        current[1] = owner[2];
        current[2] = address;
        *(int *)owner[2] = (int)current;
        owner[2] = (int)(result + 4);
        block[0x22] = 1;
    } else {
        u32 base;

        result = node;
        *(int *)(result[0] + 4) = result[1];
        *(int *)result[1] = result[0];
        base = (u32)owner[3];
        block = (int *)((((u32)result - base) / 0x8Cu) * 0x8Cu + base);
        block[0x22]++;
    }
    return result;
}
