/* apePs2MemInitHeaps__FUi -- 352 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the main heap, from the memory block announced in the scratchpad when there
 * is one, and the smaller heap that lives inside it.
 */

typedef struct ApePs2MemHeap {
    void *base;                 /* 0x00 */
    unsigned int size;          /* 0x04 */
    char pad_08[0x88];
} ApePs2MemHeap;

typedef struct BootMemory {
    unsigned int magic;         /* 0x00 */
    unsigned int count;         /* 0x04 */
    void *bases[2];             /* 0x08 */
    unsigned int sizes[2];      /* 0x10 */
} BootMemory;

#define BOOT_MEMORY ((BootMemory *)0x70000000)

extern ApePs2MemHeap D_FE_002481C0[2];
extern unsigned char *ApeAlign__H1ZPv_X01Ui_X01(void *value, unsigned int alignment);
extern void Init__13ApePs2MemHeapPvUib(ApePs2MemHeap *self, void *base, unsigned int size, unsigned char lock);
extern void *Alloc__13ApePs2MemHeapUiUi(ApePs2MemHeap *self, unsigned int alignment, unsigned int size);
extern void *memalign(unsigned int alignment, unsigned int size);

static __inline__ void GetBootBlock(unsigned int index, void **base, unsigned int *size)
{
    if (index < BOOT_MEMORY->count) {
        *base = BOOT_MEMORY->bases[index];
        *size = BOOT_MEMORY->sizes[index];
    } else {
        *base = 0;
        *size = 0;
    }
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool HasBootMemory(void)
{
    Bool found;

    found.value = 0;
    if (BOOT_MEMORY->magic == 0xDEADBEEF)
        found.value = BOOT_MEMORY->count != 0;
    return found;
}

void apePs2MemInitHeaps__FUi(unsigned int size)
{
    ApePs2MemHeap *heap;
    void *memory;

    if (HasBootMemory().value) {
        unsigned int i;

        for (i = 0; i < 1; i++) {
            void *base;
            unsigned int blockSize;

            GetBootBlock(i, &base, &blockSize);
            Init__13ApePs2MemHeapPvUib(&D_FE_002481C0[i], ApeAlign__H1ZPv_X01Ui_X01(base, 0x40), (blockSize - 0x40) & ~0x3F, 0);
        }
    } else {
        unsigned int heapSize;

        size &= ~0x3F;
        heapSize = size - 0x40000;
        memory = memalign(0x40, heapSize);
        Init__13ApePs2MemHeapPvUib(&D_FE_002481C0[0], memory, heapSize, 0);
    }
    heap = &D_FE_002481C0[0];
    memory = Alloc__13ApePs2MemHeapUiUi(heap, 0x40, 0x145000);
    Init__13ApePs2MemHeapPvUib(heap + 1, memory, 0x145000, 0);
}
