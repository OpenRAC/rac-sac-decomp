/* __21AglSimplePtlContainerR17AglEmitProperties -- 192 bytes. FE.REL 0x0E45D0 (31 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x32; 6 of 48 words differ.
 * Two issues: the base vtable address is built in a different register than
 * retail (v0 versus v1), and the ring record's field stores come out in a
 * different order. Retail writes the count field first and then the begin,
 * end, cur and head pointers in an interleaved order with the vtable
 * address build, while the attempt writes head before begin. This is
 * register allocation plus store scheduling.
 *
 * Constructor for the simple particle container. It constructs the base
 * container at an interior offset, installs the base vtable, gets a ring
 * record from the ring-buffer allocator, sizes the particle storage from
 * the emit properties' allocation count, fills in the ring fields, and
 * installs the container's own vtable.
 *
 * Reopen with the ring fields assigned in the retail order (count first,
 * then begin, end, cur and head) and the base vtable assigned through a
 * different expression form, or when the ring record's real type layout
 * from a sibling container constructor is available.
 */
typedef struct AnimAllocVt {
    unsigned char pad_00[0x18];  /* 0x00 */
    short offset;                /* 0x18 */
    void *(*alloc)(void *self);  /* 0x1C */
} AnimAllocVt;

typedef struct AnimAllocator {
    unsigned char pad_00[0x38];  /* 0x00 */
    AnimAllocVt *vt;             /* 0x38 */
} AnimAllocator;

struct AglSimplePtlRing {
    unsigned char pad_00[0x04];  /* 0x00 */
    void *begin;                 /* 0x04 */
    void *end;                   /* 0x08 */
    void *cur;                   /* 0x0C */
    void *head;                  /* 0x10 */
    int count;                   /* 0x14 */
    int pad_18;                  /* 0x18 */
};

struct AglIPtlBase {
    unsigned char pad_00[0x44];  /* 0x00 (container at self + 0x10) */
    void *vtbl;                  /* 0x44 */
    unsigned char pad_48[0x08];  /* 0x48 */
    struct AglSimplePtlRing *ring; /* 0x50 */
};

struct AglSimplePtlContainer {
    unsigned char pad_00[0x54];  /* 0x00 */
    void *vtbl;                  /* 0x54 */
};

extern void __16AglIPtlContainerR17AglEmitProperties(void *self, const void *props);
extern AnimAllocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256(void);
extern unsigned int GetNumAllocPtl__C17AglEmitProperties(const void *self);
extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern unsigned char _vt$t16AglTPtlContainer1Z12AglSimplePtl[];
extern unsigned char _vt$21AglSimplePtlContainer[];

struct AglSimplePtlContainer *__21AglSimplePtlContainerR17AglEmitProperties(
    struct AglSimplePtlContainer *self, const void *props)
{
    struct AglIPtlBase *base;
    AnimAllocator *alloc;
    struct AglSimplePtlRing *ring;
    unsigned int count;
    void *buffer;

    base = (struct AglIPtlBase *)((char *)self + 0x10);
    __16AglIPtlContainerR17AglEmitProperties(base, props);
    base->vtbl = _vt$t16AglTPtlContainer1Z12AglSimplePtl;
    alloc = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglSimplePtlUi256();
    ring = alloc->vt->alloc((char *)alloc + alloc->vt->offset);
    count = GetNumAllocPtl__C17AglEmitProperties(props);
    buffer = BucketAlloc__6ApeMemUi(count << 5);
    ring->begin = buffer;
    ring->end = (char *)buffer + (count << 5);
    ring->cur = buffer;
    ring->head = buffer;
    ring->count = count;
    ring->pad_18 = 0;
    base->ring = ring;
    self->vtbl = _vt$21AglSimplePtlContainer;
    return self;
}
