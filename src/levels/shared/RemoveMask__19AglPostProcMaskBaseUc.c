/* RemoveMask__19AglPostProcMaskBaseUc -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes one mask from the list, releasing its material and the textures the
 * material holds.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)(void *self);
} VMethod;

typedef struct ResourceVtbl {
    VMethod methods[2];
    VMethod release;            /* 0x10 */
} ResourceVtbl;

typedef struct AglTexture {
    char pad_00[0xC];
    ResourceVtbl *vtbl;         /* 0x0C */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0xC];
    ResourceVtbl *vtbl;         /* 0x0C */
    char pad_10[4];
    AglTexture *textures[5];    /* 0x14 */
    unsigned char textureCount; /* 0x28 */
} AglMaterial;

/* A counted reference to a material. */
typedef struct MaterialRef {
    AglMaterial *object;        /* 0x00 */
} MaterialRef;

typedef struct AglMaskContainer {
    MaterialRef material;       /* 0x00 */
} AglMaskContainer;

typedef struct ApeArray {
    AglMaskContainer **items;   /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    void *allocator;            /* 0x08 */
    short itemSize;             /* 0x0C */
    int flags;                  /* 0x10 */
} ApeArray;

typedef struct AglPostProcMaskBase {
    char pad_00[0x14];
    ApeArray masks;             /* 0x14 */
} AglPostProcMaskBase;

extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);
extern void Delete__t9ApeTArray1ZP16AglMaskContaineri(ApeArray *self, int index);

#define RELEASE(object) \
    (object)->vtbl->release.func((char *)(object) + (object)->vtbl->release.delta)

static __inline__ AglMaterial *Get(const MaterialRef *ref)
{
    return ref->object;
}

static __inline__ void ReleaseTexture(AglTexture *texture)
{
    RELEASE(texture);
}

static __inline__ void ReleaseMaterial(AglMaterial *material)
{
    RELEASE(material);
}

static __inline__ void ReleaseAll(MaterialRef *ref)
{
    unsigned int i = 0;

    while (i < Get(ref)->textureCount)
        ReleaseTexture(*(Get(ref)->textures + i++));
    ReleaseMaterial(Get(ref));
}

static __inline__ void DeleteMask(AglMaskContainer *mask)
{
    if (mask != 0)
        _Free__6ApeMemPv10ApeMemPool(mask, 0);
}

static __inline__ AglMaskContainer **At(const ApeArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ AglMaskContainer *GetMask(AglPostProcMaskBase *self, unsigned int index)
{
    return *At(&self->masks, index);
}

void RemoveMask__19AglPostProcMaskBaseUc(AglPostProcMaskBase *self, unsigned char index)
{
    AglMaskContainer *mask = GetMask(self, index);

    ReleaseAll(&mask->material);
    Delete__t9ApeTArray1ZP16AglMaskContaineri(&self->masks, index);
    DeleteMask(mask);
}
