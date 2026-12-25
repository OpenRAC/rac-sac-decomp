/* func_0015FD90 -- 128 bytes.
 *
 * A function of the boot executable at 0x0015FD90; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets up a heap inside a given piece of memory with func_0015F168 and stores 8
 * in its field 0x1C4. Returns the heap, or 0 when the size is not above 504,
 * the 464 bytes of the heap structure and 40 more, or is too close to the end of
 * the 32-bit range.
 */

typedef struct Heap {
    char pad_000[0x1C4];
    unsigned int flags; /* 0x1C4 */
} Heap;
typedef struct Settings {
    unsigned int unk_00; /* 0x00 */
    unsigned int unk_04; /* 0x04 */
    unsigned int unk_08; /* 0x08 */
    unsigned int unk_0C; /* 0x0C */
    unsigned int unk_10; /* 0x10 */
} Settings;

extern Settings *D_001B7E90;
extern int func_0015D730(void);
extern Heap *func_0015F168(void *base, unsigned int size);

/* One caller, func_00138BE0, sets a third argument to 0. It is unused here. */
Heap *func_0015FD90(void *base, unsigned int size, int locked)
{
    Heap *heap = 0;
    unsigned int headerSize = 464;

    func_0015D730();
    if (size > headerSize + 40 && size < -(headerSize + 40 + D_001B7E90->unk_04)) {
        heap = func_0015F168(base, size);
        heap->flags = 8;
    }
    return heap;
}
