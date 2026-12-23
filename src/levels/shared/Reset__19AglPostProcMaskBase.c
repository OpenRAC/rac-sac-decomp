/* Reset__19AglPostProcMaskBase -- 308 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes every mask from the list, releasing the materials and their textures,
 * and restores the black background and the default blend mode.
 */

typedef struct APERGBA {
    unsigned char r, g, b, a;
} APERGBA;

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
    unsigned char blendLast;    /* 0x28 */
    APERGBA background;         /* 0x29 */
    int blendSource;            /* 0x30 */
    int blendDest;              /* 0x34 */
} AglPostProcMaskBase;

extern void _Free__6ApeMemPv10ApeMemPool(void *self, int pool);
extern void Delete__t9ApeTArray1ZP16AglMaskContaineri(ApeArray *self, int index);
extern void Set__7ApeRGBAUcUcUcUc(APERGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);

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

static __inline__ unsigned int Count(const ApeArray *self)
{
    return self->count;
}

static __inline__ AglMaskContainer **At(const ApeArray *self, unsigned int index)
{
    return &self->items[index];
}

static __inline__ AglMaskContainer *GetMask(AglPostProcMaskBase *self, unsigned int index)
{
    return *At(&self->masks, index);
}

void Reset__19AglPostProcMaskBase(AglPostProcMaskBase *self)
{
    APERGBA black;

    while (Count(&self->masks) != 0) {
        AglMaskContainer *mask = GetMask(self, Count(&self->masks) - 1);

        ReleaseAll(&mask->material);
        DeleteMask(mask);
        Delete__t9ApeTArray1ZP16AglMaskContaineri(&self->masks, Count(&self->masks) - 1);
    }
    self->masks.count = 0;
    self->blendLast = 0;
    Set__7ApeRGBAUcUcUcUc(&black, 0, 0, 0, 255);
    self->background = black;
    self->blendSource = 8;
    self->blendDest = 0;
}
