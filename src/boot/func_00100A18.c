/* func_00100A18 -- 64 bytes.
 *
 * A function of the boot executable at 0x00100A18; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Waits for the next vertical blank when bit 35 of the program flags says that
 * the semaphore D_0019EF24 is in use. Returns the result of the wait, or 0.
 */

typedef struct {
    char pad_00[0x38];
    unsigned long long flags;   /* 0x38 */
} State;

extern State D_00206320;
extern int D_0019EF24;
extern int func_00190DA0(int semaphore);

static __inline__ unsigned long long FlagBit(unsigned long long flags, int bit)
{
    return (flags >> bit) & 1;
}

int func_00100A18(void)
{
    int result = 0;

    if (FlagBit(D_00206320.flags, 35))
        result = func_00190DA0(D_0019EF24);
    return result;
}
