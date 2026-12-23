/* Copy__15AglMaterialBaseRC15AglMaterialBase -- 596 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies the textures, colours, render state, shader parameters and animation
 * of another material into this one.
 */

typedef struct AVec4 {
    float x, y, z, w;
} __attribute__((aligned(16))) AVec4;

typedef struct AglTexture AglTexture;
typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglRenderState {
    unsigned long long words[6];
} AglRenderState;

typedef struct AglMaterialBase {
    char pad_00[0x14];
    AglTexture *texture[4];                 /* 0x14 */
    unsigned int field_24;                  /* 0x24 */
    unsigned char numTexture;               /* 0x28 */
    unsigned char sortLayer;                /* 0x29 */
    unsigned int sortID;                    /* 0x2C */
    AVec4 diffuse;                          /* 0x30 */
    AVec4 specular;                         /* 0x40 */
    float specularPower;                    /* 0x50 */
    unsigned char lightEnable : 1;          /* 0x54 */
    unsigned char fogEnable : 1;
    unsigned char visible : 1;
    AglRenderState state;                   /* 0x58 */
    unsigned int pass2Blend : 4;            /* 0x88 */
    unsigned int *shaderData;               /* 0x8C */
    AglMaterialAnim *anim;                  /* 0x90 */
} AglMaterialBase;

extern void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterialBase *self, AglTexture *texture);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglMaterialAnim *__15AglMaterialAnim(void *self);
extern void Copy__15AglMaterialAnimRC15AglMaterialAnim(AglMaterialAnim *self, const AglMaterialAnim *other);

static __inline__ void CopyVec4(AVec4 *to, const AVec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ unsigned char GetLightEnable(const AglMaterialBase *self)
{
    return self->lightEnable;
}

static __inline__ unsigned char GetFogEnable(const AglMaterialBase *self)
{
    return self->fogEnable;
}

static __inline__ unsigned char GetVisible(const AglMaterialBase *self)
{
    return self->visible;
}

static __inline__ void CreateShaderData(AglMaterialBase *self)
{
    if (self->shaderData == 0)
        self->shaderData = _Alloc__6ApeMemUi10ApeMemPooli(0x30, 0, 16);
}

static __inline__ void CopyShaderData(AglMaterialBase *self, const AglMaterialBase *other)
{
    unsigned int i;

    CreateShaderData(self);
    for (i = 0; i < 12; i++)
        self->shaderData[i] = other->shaderData[i];
}

static __inline__ void CreateAnimData(AglMaterialBase *self)
{
    if (self->anim == 0)
        self->anim = __15AglMaterialAnim(_Alloc__6ApeMemUi10ApeMemPooli(0x98, 0, 16));
}

void Copy__15AglMaterialBaseRC15AglMaterialBase(AglMaterialBase *self, const AglMaterialBase *other)
{
    unsigned int i;

    for (i = 0; i < other->numTexture; i++)
        AddTexture__15AglMaterialBaseP10AglTexture(self, other->texture[i]);
    self->field_24 = other->field_24;
    self->sortLayer = other->sortLayer;
    CopyVec4(&self->diffuse, &other->diffuse);
    CopyVec4(&self->specular, &other->specular);
    self->specularPower = other->specularPower;
    self->lightEnable = GetLightEnable(other);
    self->fogEnable = GetFogEnable(other);
    self->visible = GetVisible(other);
    self->state = other->state;
    self->pass2Blend = other->pass2Blend;
    if (other->shaderData != 0) {
        CopyShaderData(self, other);
    }
    if (other->anim != 0) {
        CreateAnimData(self);
        Copy__15AglMaterialAnimRC15AglMaterialAnim(self->anim, other->anim);
    }
}
