/* CreateAnimCompositor__17ApeAnimCompositor -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a new animation compositor from the allocator, constructs it,
 * copies the owner's field at 0x70, assigns the channel data and marks the
 * new compositor at 0xC6.
 */

typedef struct ApeAnimCompositor ApeAnimCompositor;

/* Allocator record reached through the allocator at +0x38. */
typedef struct AnimAllocVt {
    unsigned char pad_00[0x18];  /* 0x00 */
    short offset;                /* 0x18 */
    void *(*alloc)(void *self);  /* 0x1C */
} AnimAllocVt;

typedef struct AnimAllocator {
    unsigned char pad_00[0x38];  /* 0x00 */
    AnimAllocVt *vt;             /* 0x38 */
} AnimAllocator;

struct ApeAnimCompositor {
    unsigned char pad_00[0x70];  /* 0x00 */
    void *field_70;              /* 0x70 */
    unsigned char pad_74[0x52];  /* 0x74 */
    unsigned char flag_C6;       /* 0xC6 */
};

extern AnimAllocator *GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96(void);
extern ApeAnimCompositor *__17ApeAnimCompositor(void *mem);
extern void AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(ApeAnimCompositor *obj, ApeAnimCompositor *src);

ApeAnimCompositor *CreateAnimCompositor__17ApeAnimCompositor(ApeAnimCompositor *self)
{
    AnimAllocator *alloc;
    ApeAnimCompositor *obj;

    alloc = GetAllocator__t14ApeTMemClassFL2Z17ApeAnimCompositorUi96();
    obj = __17ApeAnimCompositor(alloc->vt->alloc((char *)alloc + alloc->vt->offset));
    obj->field_70 = self->field_70;
    AssignChannelData__15ApeAnimTreeNodeP15ApeAnimTreeNode(obj, self);
    obj->flag_C6 = 1;
    return obj;
}
