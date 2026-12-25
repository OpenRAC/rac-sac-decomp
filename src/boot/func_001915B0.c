/* func_001915B0 -- 164 bytes.
 *
 * Writes back and drops
 * the lines of the data cache that hold an address from start to end: reads the
 * tag of each of the 64 lines in both ways.
 *
 * Adapted from OpenRAC/rac4-decomp, src/core/00127390.c (GPL-3.0).
 */

#define CACHE_SIZE 0x1000
#define CACHE_LINE 0x40
#define TAG_ADDRESS 0xFFFFF000
#define CACHE_READ_TAG 0x10
#define CACHE_WRITE_BACK_DROP 0x14

/* Waits until the loads and stores before it are complete. */
static __inline__ void EeSync(void)
{
    __asm__ __volatile__("sync");
}

/* Does one operation of the data cache on the line at address + way. */
static __inline__ void EeCache(int operation, int way, unsigned int address)
{
    __asm__ __volatile__("cache %0,%1(%2)" : : "i"(operation), "i"(way), "r"(address));
}

/* Reads the cache tag that the last cache operation left in TagLo. */
static __inline__ unsigned int EeTagLo(void)
{
    unsigned int r;

    __asm__ __volatile__("mfc0 %0,$28" : "=r"(r));
    return r;
}

void func_001915B0(unsigned int start, unsigned int end)
{
    int line;
    unsigned int address;

    for (line = 0; line < CACHE_SIZE; line += CACHE_LINE) {
        EeSync();
        EeCache(CACHE_READ_TAG, 0, line);
        EeSync();
        address = (EeTagLo() & TAG_ADDRESS) + line;
        if (address >= start && address <= end) {
            EeSync();
            EeCache(CACHE_WRITE_BACK_DROP, 0, line);
            EeSync();
        }
        EeSync();
        EeCache(CACHE_READ_TAG, 1, line);
        EeSync();
        address = (EeTagLo() & TAG_ADDRESS) + line;
        if (address >= start && address <= end) {
            EeSync();
            EeCache(CACHE_WRITE_BACK_DROP, 1, line);
            EeSync();
        }
        EeSync();
    }
}
