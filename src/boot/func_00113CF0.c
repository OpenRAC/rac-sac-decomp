/* func_00113CF0 -- 188 bytes.
 *
 * Returns the index of a texture memory block in the table of registered blocks
 * and adds the block when it is new. The value behind the last argument is
 * cleared first. Without a block it prints a message and returns -1; -1 is also
 * the result when the table of 128 entries is full. The step of the local count
 * behind the store has no effect: the function never reads it again. It is known
 * only from the second register that holds the old count; no form that was tried
 * without it matches.
 */

extern int D_001B1AB4;                      /* number of registered blocks */
extern const char D_001FB960[];
extern void *D_002884B0[128];               /* the registered blocks */
extern int func_00186368(const char *format, ...);

unsigned int func_00113CF0(void *memory, int unused1, int unused2, int *result)
{
    int i;
    int index;
    int slot;
    int count;

    *result = 0;
    if (memory == 0) {
        func_00186368(D_001FB960);
    } else if ((count = D_001B1AB4) < 128) {
        slot = D_001B1AB4;
        index = -1;
        for (i = 0; i < D_001B1AB4; i++) {
            if (D_002884B0[i] == memory)
                index = i;
        }
        if (index == -1) {
            D_002884B0[count++] = memory;
            D_001B1AB4++;
            return slot;
        }
        return index;
    }
    return 0xFFFFFFFF;
}
