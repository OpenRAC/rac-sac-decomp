/* New__t12ApeTFreeList1Z24ApeAnimStreamInstanceTag -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes a block from the free list and constructs an animation stream tag in it.
 */

struct ApeFreeList;

typedef struct ApeAnimStreamInstanceTag {
    char pad_00[0xC];
    const void *vtable;                     /* 0x0C */
    int field_10;                           /* 0x10 */
    int field_14;                           /* 0x14 */
    int field_18;                           /* 0x18 */
} ApeAnimStreamInstanceTag;

extern const char _vt$24ApeAnimStreamInstanceTag[];
extern void *Alloc__11ApeFreeList(struct ApeFreeList *self);

static __inline__ ApeAnimStreamInstanceTag *Construct(ApeAnimStreamInstanceTag *self)
{
    self->vtable = _vt$24ApeAnimStreamInstanceTag;
    self->field_10 = 0;
    self->field_14 = 0;
    self->field_18 = 0;
    return self;
}

ApeAnimStreamInstanceTag *New__t12ApeTFreeList1Z24ApeAnimStreamInstanceTag(struct ApeFreeList *self)
{
    ApeAnimStreamInstanceTag *tag = Alloc__11ApeFreeList(self);

    if (tag != 0) {
        Construct(tag);
    }
    return tag;
}
