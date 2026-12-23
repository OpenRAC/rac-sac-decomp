/* _$_15AglMaterialBase -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a material: frees its animation and shader data, releases the
 * textures of the used slots, then destroys the slots and the base object.
 */

typedef struct AglTexture AglTexture;

typedef struct ApeTRefPtr_AglTexture {
    AglTexture *ptr;
} ApeTRefPtr_AglTexture;

typedef struct AglMaterialBase {
    char pad_00[0xC];
    const void *vtbl;                       /* 0x0C */
    int field_10;
    ApeTRefPtr_AglTexture textures[4];      /* 0x14 */
    int field_24;
    unsigned char numTexture;               /* 0x28 */
    char pad_29[0x63];
    void *shaderData;                       /* 0x8C */
    void *anim;                             /* 0x90 */
} AglMaterialBase;

extern const char _vt$15AglMaterialBase[];
extern void _Free__6ApeMemPv10ApeMemPool(void *allocation, int pool);
extern void SetTexture__15AglMaterialBaseP10AglTexturei(AglMaterialBase *self, AglTexture *texture, int index);
extern void _$_t10ApeTRefPtr1Z10AglTexture(ApeTRefPtr_AglTexture *self, int flags);
extern void _$_10ApeBaseObj(void *self, int flags);

static __inline__ void DestroyTextureRefs(ApeTRefPtr_AglTexture *refs, int count)
{
    if (refs != 0) {
        ApeTRefPtr_AglTexture *ref = refs + count;

        while (refs != ref) {
            ref--;
            _$_t10ApeTRefPtr1Z10AglTexture(ref, 0);
        }
    }
}

void _$_15AglMaterialBase(AglMaterialBase *self, int flags)
{
    int i;

    self->vtbl = _vt$15AglMaterialBase;
    if (self->anim != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->anim, 0);
        self->anim = 0;
    }
    if (self->shaderData != 0) {
        _Free__6ApeMemPv10ApeMemPool(self->shaderData, 0);
        self->shaderData = 0;
    }
    for (i = 0; i < self->numTexture; i++)
        SetTexture__15AglMaterialBaseP10AglTexturei(self, 0, i);
    DestroyTextureRefs(self->textures, 4);
    _$_10ApeBaseObj(self, flags);
}
