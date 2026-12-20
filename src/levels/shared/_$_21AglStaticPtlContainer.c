/* _$_21AglStaticPtlContainer -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destructor for the static particle container: installs the container
 * vtable, releases the element buffer through the particle allocator, then
 * runs the base container destructor.
 */

struct StaticPtlNode {
    int x00;
    void *data;                   /* 0x04 */
    unsigned char pad_08[0xC];
    int count;                    /* 0x14 */
};

struct StaticPtlAllocOps {
    unsigned char pad_00[0x20];
    short offset;                 /* 0x20 */
    unsigned char pad_22[2];
    void (*release)(void *, void *); /* 0x24 */
};

struct StaticPtlAllocator {
    unsigned char pad_00[0x38];
    struct StaticPtlAllocOps *ops; /* 0x38 */
};

struct StaticPtlContainer {
    unsigned char pad_00[0x44];
    void *vtable;                 /* 0x44 */
    unsigned char pad_48[0x8];
    struct StaticPtlNode *node;   /* 0x50 */
};

extern char _vt$t16AglTPtlContainer1Z12AglStaticPtl[];
extern void BucketFree__6ApeMemPvUi(void *ptr, unsigned int size);
extern struct StaticPtlAllocator *GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256(void);
extern void _$_16AglIPtlContainer(struct StaticPtlContainer *self, int flags);

void _$_21AglStaticPtlContainer(struct StaticPtlContainer *self, int flags)
{
    struct StaticPtlNode *node = self->node;
    struct StaticPtlAllocator *alloc;

    self->vtable = _vt$t16AglTPtlContainer1Z12AglStaticPtl;
    if (node != 0) {
        BucketFree__6ApeMemPvUi(node->data, node->count << 4);
        alloc = GetAllocator__t14ApeTMemClassFL2Zt11ApeTRingBuf1Z12AglStaticPtlUi256();
        alloc->ops->release((char *)alloc + alloc->ops->offset, node);
    }
    _$_16AglIPtlContainer(self, flags);
}
