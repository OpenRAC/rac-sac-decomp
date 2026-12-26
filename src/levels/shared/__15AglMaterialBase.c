/* __15AglMaterialBase -- 684 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructor of a material without textures: white, with light and fog on, visible, with the
 * default drawing state, and with the next free sorting number. As in the retail code, the four
 * texture references are cleared again after their constructors, and the blend of the second pass
 * is set twice to the same value.
 */

typedef struct AVec4 {
    float x, y, z, w;
} AVec4;

typedef struct AglTexture AglTexture;

typedef struct ApeTRefPtr_AglTexture {
    AglTexture *ptr;
} ApeTRefPtr_AglTexture;

typedef struct AglBlendState {
    unsigned int enable : 1;            /* 0x00 */
    unsigned int mode : 16;
} AglBlendState;

typedef struct AglDepthState {
    unsigned int test : 1;              /* 0x00 */
    unsigned int func : 16;
    unsigned short unk_04;              /* 0x04 */
} AglDepthState;

typedef struct AglRenderStateBase {
    AglBlendState blend;                /* 0x00 */
    unsigned short alphaRef;            /* 0x04 */
    unsigned short alphaFunc;           /* 0x06 */
    AglDepthState depth;                /* 0x08 */
} AglRenderStateBase;

typedef struct AglRenderState {
    AglRenderStateBase base;            /* 0x00 */
    unsigned long alpha;                /* 0x10 */
    unsigned long unk_18;               /* 0x18 */
    unsigned long test;                 /* 0x20 */
    unsigned long unk_28;               /* 0x28 */
} AglRenderState;

typedef struct ApeBaseObj {
    short refCount;                     /* 0x00 */
    unsigned int type : 6;              /* 0x02 */
    unsigned int field_02_6 : 10;
    unsigned int uniqueID : 22;         /* 0x04 */
    unsigned int state : 4;
    unsigned int field_07_2 : 6;
    void *tag;                          /* 0x08 */
    const void *vtbl;                   /* 0x0C */
} ApeBaseObj;

typedef struct AglMaterialBase {
    ApeBaseObj base;                    /* 0x00 */
    int shader;                         /* 0x10 */
    ApeTRefPtr_AglTexture textures[4];  /* 0x14 */
    int field_24;                       /* 0x24 */
    unsigned char numTexture;           /* 0x28 */
    unsigned char sortLayer;            /* 0x29 */
    unsigned int sortID;                /* 0x2C */
    AVec4 diffuse;                      /* 0x30 */
    AVec4 specular;                     /* 0x40 */
    float specularPower;                /* 0x50 */
    unsigned long lightEnable : 1;      /* 0x54 */
    unsigned long fogEnable : 1;
    unsigned long visible : 1;
    AglRenderState renderState;         /* 0x58 */
    unsigned long pass2Blend : 4;       /* 0x88 */
    void *shaderData;                   /* 0x8C */
    void *anim;                         /* 0x90 */
} AglMaterialBase;

typedef struct Counter {
    unsigned int value;
} Counter;

extern const char _vt$10ApeBaseObj[];
extern const char _vt$15AglMaterialBase[];
extern Counter _10ApeBaseObj$s_uniqueID;
extern Counter _15AglMaterialBase$s_sortID;
extern const AVec4 _10AVec4Const$ONE;
extern void *__t10ApeTRefPtr1Z6ApeTagP6ApeTag(void **self, void *tag);
extern void *__t10ApeTRefPtr1Z10AglTexture(ApeTRefPtr_AglTexture *self);
extern void *__as__t10ApeTRefPtr1Z10AglTextureP10AglTexture(ApeTRefPtr_AglTexture *self, AglTexture *texture);
extern void SetPass2ALPHA__14AglRenderStateUi(AglRenderState *state, unsigned int alpha);

static __inline__ void ConstructBaseObj(ApeBaseObj *self, unsigned int type)
{
    self->refCount = 1;
    self->vtbl = _vt$10ApeBaseObj;
    self->type = type;
    self->uniqueID = ++_10ApeBaseObj$s_uniqueID.value;
    self->state = 0;
    __t10ApeTRefPtr1Z6ApeTagP6ApeTag(&self->tag, 0);
}

static __inline__ void ConstructTextureRefs(ApeTRefPtr_AglTexture *refs, int last)
{
    do {
        __t10ApeTRefPtr1Z10AglTexture(refs);
        refs++;
        last--;
    } while (last != -1);
}

static __inline__ void SetBlendAlpha(AglRenderState *state, unsigned int mode)
{
    unsigned long alpha;

    switch (mode) {
    case 0:
    case 1:
    default:
        alpha = 0x8000000064;
        break;
    case 2:
        alpha = 0x44;
        break;
    case 3:
        alpha = 0x48;
        break;
    case 4:
        alpha = 0x42;
        break;
    }
    SetPass2ALPHA__14AglRenderStateUi(state, alpha);
}

static __inline__ void ConstructBlend(AglBlendState *self)
{
    self->enable = 0;
    self->mode = 4;
}

static __inline__ void ConstructAlpha(AglRenderStateBase *self)
{
    self->alphaFunc = 5;
    self->alphaRef = 0;
}

static __inline__ void ConstructDepth(AglDepthState *self)
{
    self->unk_04 = 0;
    self->test = 1;
    self->func = 2;
}

static __inline__ void ConstructRenderState(AglRenderState *self)
{
    ConstructBlend(&self->base.blend);
    ConstructAlpha(&self->base);
    ConstructDepth(&self->base.depth);
    self->alpha = 0x8000000064;
    SetPass2ALPHA__14AglRenderStateUi(self, 0x44);
    self->test = 0x50000;
}

static __inline__ void SetLightEnable(AglMaterialBase *self,  int  on) { self->lightEnable = on; }
static __inline__ void SetFogEnable(AglMaterialBase *self,  int  on) { self->fogEnable = on; }
static __inline__ void SetVisibility(AglMaterialBase *self,  int  on) { self->visible = on; }

static __inline__ void CopyVec4(AVec4 *to, const AVec4 *from)
{
    to->x = from->x;
    to->y = from->y;
    to->z = from->z;
    to->w = from->w;
}

static __inline__ void SetPass2BlendMode(AglMaterialBase *self, unsigned int mode)
{
    self->pass2Blend = mode;
    SetBlendAlpha(&self->renderState, mode);
}

AglMaterialBase *__15AglMaterialBase(AglMaterialBase *self)
{
    int i;

    ConstructBaseObj(&self->base, 4);
    self->base.vtbl = _vt$15AglMaterialBase;
    ConstructTextureRefs(self->textures, 3);
    ConstructRenderState(&self->renderState);
    self->shader = 0;
    for (i = 0; i < 4; i++) {
        __as__t10ApeTRefPtr1Z10AglTextureP10AglTexture(&self->textures[i], 0);
    }
    self->numTexture = 0;
    self->sortID = _15AglMaterialBase$s_sortID.value++;
    CopyVec4(&self->diffuse, &_10AVec4Const$ONE);
    CopyVec4(&self->specular, &_10AVec4Const$ONE);
    self->specularPower = 1.0f;
    SetLightEnable(self, 1);
    SetFogEnable(self, 1);
    SetVisibility(self, 1);
    SetPass2BlendMode(self, 2);
    self->anim = 0;
    self->shaderData = 0;
    return self;
}
