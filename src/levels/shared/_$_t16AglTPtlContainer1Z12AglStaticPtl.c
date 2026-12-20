/* _$_t16AglTPtlContainer1Z12AglStaticPtl -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the static particle container: installs its virtual table,
 * releases the particle buffer when one is held (16 bytes per particle,
 * returning the buffer record to the class allocator), then runs the base
 * container destructor.
 *
 * Adapted from rac-sac-decomp src/levels/shared/_$_14ApeSkeletonDef.c.
 */

typedef struct VtEntry {
    short delta;
    short index;
    void (*fn)(void *self, void *object);
} VtEntry;

typedef struct Allocator {
    char pad_00[0x38];
    VtEntry *vtable;          /* 0x38 */
} Allocator;

typedef struct PtlBuffer {
    char pad_00[0x4];
    void *data;               /* 0x04 */
    char pad_08[0xC];
    int count;                /* 0x14 */
} PtlBuffer;

typedef struct TPtlContainer {
    char pad_00[0x44];
    const void *vtable;       /* 0x44 */
    char pad_48[0x8];
    PtlBuffer *buffer;        /* 0x50 */
} TPtlContainer;

extern char _vt$t16AglTPtlContainer1Z12AglStaticPtl[];
extern void BucketFree__6ApeMemPvUi(void *p, unsigned int size);
extern Allocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256(void);
extern void _$_16AglIPtlContainer(void *self, int flags);

void _$_t16AglTPtlContainer1Z12AglStaticPtl(TPtlContainer *self, int flags)
{
    PtlBuffer *buf;

    self->vtable = _vt$t16AglTPtlContainer1Z12AglStaticPtl;
    buf = self->buffer;
    if (buf) {
        Allocator *alloc;

        BucketFree__6ApeMemPvUi(buf->data, buf->count * 16);
        alloc = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256();
        alloc->vtable[4].fn((char *)alloc + alloc->vtable[4].delta, buf);
    }
    _$_16AglIPtlContainer(self, flags);
}
