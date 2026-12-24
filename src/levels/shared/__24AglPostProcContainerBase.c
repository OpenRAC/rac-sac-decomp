/* __24AglPostProcContainerBase -- 904 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the set of post-process effects (bloom, depth of field,
 * desaturation, blur, radial blur, mask and screen warp), lists them and
 * leaves them all disabled.
 * The common initialisation of an effect clears its name and sets a method
 * table before the effect sets its own, and the mask's count is cleared twice.
 * The retail code performs these repeated stores; only the clearing of the
 * name is absent there for depth of field, blur and radial blur.
 */

typedef struct Vec3Aligned {
    float x, y, z;
} __attribute__((aligned(16))) Vec3Aligned;

typedef struct ApeRGBA {
    unsigned char r, g, b, a;
} ApeRGBA;

typedef struct AglIPostProc {
    unsigned char enabled;      /* 0x00 */
    unsigned char active;       /* 0x01 */
    const char *name;           /* 0x04 */
    unsigned char field_08;     /* 0x08 */
    unsigned int hash;          /* 0x0C */
    const void *vtable;         /* 0x10 */
} AglIPostProc;

typedef struct AglPostProcBloom {
    AglIPostProc base;          /* 0x00 */
    Vec3Aligned size;           /* 0x20 */
    float scale;                /* 0x30 */
    unsigned char passes;       /* 0x34 */
} AglPostProcBloom;

typedef struct AglPostProcDoF {
    AglIPostProc base;          /* 0x00 */
    unsigned char passes;       /* 0x14 */
    float field_18;             /* 0x18 */
    float field_1C;             /* 0x1C */
    float field_20;             /* 0x20 */
    float field_24;             /* 0x24 */
    unsigned char field_28;     /* 0x28 */
} AglPostProcDoF;

typedef struct AglPostProcDesaturation {
    AglIPostProc base;          /* 0x00 */
    float amount;               /* 0x14 */
    Vec3Aligned color;          /* 0x20 */
    int pad_30[4];
} AglPostProcDesaturation;

typedef struct AglPostProcBlur {
    AglIPostProc base;          /* 0x00 */
    unsigned char passes;       /* 0x14 */
    float amount;               /* 0x18 */
} AglPostProcBlur;

typedef struct AglPostProcRadialBlur {
    AglIPostProc base;          /* 0x00 */
    unsigned char passes;       /* 0x14 */
    float amount;               /* 0x18 */
    float scale;                /* 0x1C */
} AglPostProcRadialBlur;

typedef struct ApeArray {
    void *data;                 /* 0x00 */
    unsigned short count;       /* 0x04 */
    unsigned short capacity;    /* 0x06 */
    int field_08;               /* 0x08 */
    unsigned short stride;      /* 0x0C */
    int field_10;               /* 0x10 */
} ApeArray;

typedef struct AglPostProcMask {
    AglIPostProc base;          /* 0x00 */
    ApeArray masks;             /* 0x14 */
    unsigned char blendOnFrameBufferLast; /* 0x28 */
    ApeRGBA background;         /* 0x29 */
    int blendSource;            /* 0x30 */
    int blendDest;              /* 0x34 */
} AglPostProcMask;

typedef struct AglPostProcScreenWarp {
    AglIPostProc base;          /* 0x00 */
    char pad_14[0x1690 - 0x14];
} AglPostProcScreenWarp;

typedef struct AglPostProcContainerBase {
    AglIPostProc *effects[7];   /* 0x0000 */
    AglPostProcBloom bloom;     /* 0x0020 */
    AglPostProcDoF dof;         /* 0x0060 */
    AglPostProcDesaturation desaturation; /* 0x0090 */
    AglPostProcBlur blur;       /* 0x00D0 */
    AglPostProcRadialBlur radialBlur; /* 0x00EC */
    AglPostProcMask mask;       /* 0x010C */
    AglPostProcScreenWarp screenWarp; /* 0x0144 */
    const void *vtable;         /* 0x17D4 */
} AglPostProcContainerBase;

extern const char _vt$24AglPostProcContainerBase[];
extern const char _vt$12AglIPostProc[];
extern const char _vt$20AglPostProcBloomBase[];
extern const char _vt$16AglPostProcBloom[];
extern const char _vt$18AglPostProcDoFBase[];
extern const char _vt$14AglPostProcDoF[];
extern const char _vt$27AglPostProcDesaturationBase[];
extern const char _vt$23AglPostProcDesaturation[];
extern const char _vt$19AglPostProcBlurBase[];
extern const char _vt$15AglPostProcBlur[];
extern const char _vt$25AglPostProcRadialBlurBase[];
extern const char _vt$21AglPostProcRadialBlur[];
extern const char _vt$19AglPostProcMaskBase[];
extern const char _vt$15AglPostProcMask[];
extern const char _vt$21AglPostProcScreenWarp[];
extern const char D_FE_001293D0[];
extern const char D_FE_001293D8[];
extern const char D_FE_001293E0[];
extern const char D_FE_001293F0[];
extern const char D_FE_001293F8[];
extern const char D_FE_00129408[];

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Set__7ApeRGBAUcUcUcUc(ApeRGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern AglPostProcScreenWarp *__25AglPostProcScreenWarpBase(AglPostProcScreenWarp *self);

static __inline__ void InitPostProc(AglIPostProc *self)
{
    self->vtable = _vt$12AglIPostProc;
    self->enabled = 0;
    self->active = 0;
    self->name = 0;
    self->field_08 = 0;
}

static __inline__ void SetName(AglIPostProc *self, const char *name)
{
    self->name = name;
    self->hash = GenerateHash32__7ApeHashPCc(name);
}

static __inline__ void SetVec(Vec3Aligned *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ AglPostProcBloom *InitBloom(AglPostProcBloom *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$20AglPostProcBloomBase;
    SetVec(&self->size, 64.0f, 64.0f, 64.0f);
    self->scale = 3.0f;
    self->passes = 4;
    SetName(&self->base, D_FE_001293D0);
    self->base.vtable = _vt$16AglPostProcBloom;
    return self;
}

static __inline__ AglPostProcDoF *InitDoF(AglPostProcDoF *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$18AglPostProcDoFBase;
    self->passes = 4;
    self->field_18 = 2.0f;
    self->field_1C = 10.0f;
    self->field_20 = 2.0f;
    self->field_24 = 1.0f;
    self->field_28 = 1;
    SetName(&self->base, D_FE_001293F0);
    self->base.vtable = _vt$14AglPostProcDoF;
    return self;
}

static __inline__ AglPostProcDesaturation *InitDesaturation(AglPostProcDesaturation *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$27AglPostProcDesaturationBase;
    self->amount = 1.0f;
    SetVec(&self->color, 255.0f, 255.0f, 255.0f);
    SetName(&self->base, D_FE_001293E0);
    self->base.vtable = _vt$23AglPostProcDesaturation;
    return self;
}

static __inline__ AglPostProcBlur *InitBlur(AglPostProcBlur *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$19AglPostProcBlurBase;
    self->passes = 4;
    self->amount = 0.0f;
    SetName(&self->base, D_FE_001293D8);
    self->base.vtable = _vt$15AglPostProcBlur;
    return self;
}

static __inline__ AglPostProcRadialBlur *InitRadialBlur(AglPostProcRadialBlur *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$25AglPostProcRadialBlurBase;
    self->passes = 1;
    self->amount = 0.05f;
    self->scale = 0.9f;
    SetName(&self->base, D_FE_001293F8);
    self->base.vtable = _vt$21AglPostProcRadialBlur;
    return self;
}

static __inline__ ApeArray *InitArray(ApeArray *self, int stride)
{
    self->data = 0;
    self->count = 0;
    self->capacity = 0;
    self->field_08 = 0;
    self->stride = stride;
    self->field_10 = 0;
    return self;
}

static __inline__ void ClearArray(ApeArray *self)
{
    self->count = 0;
}

static __inline__ AglPostProcMask *InitMask(AglPostProcMask *self)
{
    InitPostProc(&self->base);
    self->base.vtable = _vt$19AglPostProcMaskBase;
    InitArray(&self->masks, 4);
    self->blendOnFrameBufferLast = 0;
    Set__7ApeRGBAUcUcUcUc(&self->background, 0, 0, 0, 0xFF);
    self->blendSource = 8;
    self->blendDest = 0;
    SetName(&self->base, D_FE_00129408);
    ClearArray(&self->masks);
    self->base.vtable = _vt$15AglPostProcMask;
    return self;
}

static __inline__ AglPostProcScreenWarp *InitScreenWarp(AglPostProcScreenWarp *self)
{
    __25AglPostProcScreenWarpBase(self);
    self->base.vtable = _vt$21AglPostProcScreenWarp;
    return self;
}

AglPostProcContainerBase *__24AglPostProcContainerBase(AglPostProcContainerBase *self)
{
    unsigned char i;

    self->vtable = _vt$24AglPostProcContainerBase;
    InitBloom(&self->bloom);
    InitDoF(&self->dof);
    InitDesaturation(&self->desaturation);
    InitBlur(&self->blur);
    InitRadialBlur(&self->radialBlur);
    InitMask(&self->mask);
    InitScreenWarp(&self->screenWarp);
    self->effects[0] = &self->bloom.base;
    self->effects[1] = &self->dof.base;
    self->effects[2] = &self->blur.base;
    self->effects[3] = &self->radialBlur.base;
    self->effects[4] = &self->desaturation.base;
    self->effects[5] = &self->mask.base;
    self->effects[6] = &self->screenWarp.base;
    for (i = 0; i < 7; i++)
        self->effects[i]->enabled = 0;
    return self;
}
