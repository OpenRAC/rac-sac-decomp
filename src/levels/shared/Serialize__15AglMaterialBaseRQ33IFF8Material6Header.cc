/* Serialize__15AglMaterialBaseRQ33IFF8Material6Header -- 1500 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills a material from the header of the file: hash, texture (found by its hash, or the
 * default one), diffuse and specular colours, specular power, blending, culling, wrap modes
 * of the texture, lighting and fog, depth write and test, sort layer, shader profile. A mode
 * out of range stops in the debugger and counts as the first one. The retail code also stores
 * the table of the base class in a new texture list before its own, computes the test register
 * for the depth write and again for the depth test, and holds the same code three times for
 * the sort layers 64, 80 and 96. It builds each colour in a temporary whose first two
 * components it never reads back.
 */

/* The key of a search. A method of the game that takes one by value reads it through an address,
   as the compiler does for a class with a copy constructor of its own. */
struct ApeHashStr {
    unsigned int hash;                      /* 0x00 */

    ApeHashStr(unsigned int value) : hash(value) {}
    ApeHashStr(const ApeHashStr &other) : hash(other.hash) {}
};

typedef struct ApeLList { char pad_00[0xC]; } ApeLList;

typedef struct ApeFreeList {
    ApeLList lists[3];                      /* 0x00 */
    void *field24;                          /* 0x24 */
    char pad_28[0xC];
    const char *name;                       /* 0x34 */
    const void *vtable;                     /* 0x38 */
} ApeFreeList;

typedef struct AglTDeferredMgr {
    ApeFreeList *list;                      /* 0x00 */
    unsigned int count;                     /* 0x04 */
} AglTDeferredMgr;

typedef struct AVec4 { float x, y, z, w; } AVec4;

typedef struct Color4 { float x, y, z, w; } Color4;
typedef struct ApeRGBA { unsigned char r, g, b, a; } ApeRGBA;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    int unk_00;                             /* 0x00 */
    int unk_04;                             /* 0x04 */
    union {
        struct {
            unsigned short pad_00[2];
            unsigned short cull;            /* 0x0C */
        } half;
        unsigned long long mode;            /* 0x08 */
        struct {
            unsigned long long depthWrite : 1;
            unsigned long long depthTest : 16;
            unsigned long long rest : 47;
        } bits;
    } u;
    unsigned long long alpha;               /* 0x10 */
    unsigned long long unk_18;              /* 0x18 */
    unsigned long long test;                /* 0x20 */
} RenderState;

typedef struct AglTexture AglTexture;

typedef struct TextureVtbl {
    char pad_00[0x20];
    short wrapDelta;                        /* 0x20 */
    short wrapIndex;
    void (*setWrapMode)(void *self, int u, int v, int w);   /* 0x24 */
} TextureVtbl;

struct AglTexture {
    short refCount;                         /* 0x00 */
    char pad_02[0xA];
    TextureVtbl *vtbl;                      /* 0x0C */
    char pad_10[0x20];
    unsigned int hash;                      /* 0x30 */
};

typedef struct AglMaterial {
    char pad_00[0x10];
    struct AglShaderProfile *shader;        /* 0x10 */
    char pad_14[0x10];
    unsigned int hash;                      /* 0x24 */
    unsigned char numTexture;               /* 0x28 */
    unsigned char sortLayer;                /* 0x29 */
    char pad_2A[6];
    Color4 diffuse;                         /* 0x30 */
    Color4 specular;                        /* 0x40 */
    float specularPower;                    /* 0x50 */
    unsigned int light : 1;          /* 0x54 */
    unsigned int fog : 1;
    unsigned int visible : 1;
    RenderState state;                      /* 0x58 */
} AglMaterial;

typedef struct Header {
    unsigned int textureHash;               /* 0x00 */
    char pad_04[0x10];
    unsigned int hash;                      /* 0x14 */
    char pad_18[0x20];
    unsigned char blend;                    /* 0x38 */
    unsigned char cull;                     /* 0x39 */
    unsigned char flags;                    /* 0x3A */
    ApeRGBA diffuse;                        /* 0x3B */
    ApeRGBA specular;                       /* 0x3F */
    char pad_43;
    float specularPower;                    /* 0x44 */
    unsigned char wrapU;                    /* 0x48 */
    unsigned char wrapV;                    /* 0x49 */
    unsigned char sortLayer;                /* 0x4A */
} Header;

extern "C" AglTDeferredMgr *_t15AglTDeferredMgr1Z10AglTexture$s_pInst;
extern "C" unsigned char _vt$11ApeFreeList[];
extern "C" unsigned char _vt$t12ApeTFreeList1Z10AglTexture[];
extern "C" const char D_FE_00128690[];
extern "C" const int D_FE_00108C28[];
extern "C" const int D_FE_00108C40[];
extern "C" const int D_FE_00108C50[];
extern "C" void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern "C" void Reset__8ApeLList(ApeLList *self);
extern "C" void Create__11ApeFreeListUiUiP12ApeAllocatorb(ApeFreeList *self, unsigned int elementSize, unsigned int count, void *allocator, int clear);
extern "C" AglTexture *GetFirstObject__t12ApeTFreeList1Z10AglTexture(ApeFreeList *self);
extern "C" AglTexture *GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(ApeFreeList *self, AglTexture *object);
extern "C" void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern "C" unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern "C" void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);
extern "C" AglTexture *GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(int type);
extern "C" void AddTexture__15AglMaterialBaseP10AglTexture(AglMaterial *self, AglTexture *texture);
extern "C" struct AglShaderProfile *Serialize__19AglShaderProfileMgrP11AglMaterialRQ33IFF8Material6Header(AglMaterial *material, Header &header);

/* Stops at a breakpoint, with the code that the retail holds. */
static __inline__ void EeBreak(void)
{
    __asm__ __volatile__("break 0,1");
}

static __inline__ void CreateTextureList(AglTDeferredMgr *mgr)
{
    ApeFreeList *list = (ApeFreeList *)_Alloc__6ApeMemUi10ApeMemPooli(sizeof(*list), 0, 16);
    unsigned int count = mgr->count;
    const char *name = D_FE_00128690;

    list->vtable = _vt$11ApeFreeList;
    Reset__8ApeLList(&list->lists[0]);
    Reset__8ApeLList(&list->lists[1]);
    Reset__8ApeLList(&list->lists[2]);
    list->field24 = 0;
    list->vtable = _vt$t12ApeTFreeList1Z10AglTexture;
    list->name = name;
    Create__11ApeFreeListUiUiP12ApeAllocatorb(list, 0xC8, count, 0, 0);
    mgr->list = list;
}

static __inline__ AglTexture *FindInTextures(AglTDeferredMgr *mgr, const ApeHashStr &key)
{
    AglTexture *texture;

    for (texture = GetFirstObject__t12ApeTFreeList1Z10AglTexture(mgr->list); texture != 0;
    texture = GetNextObject__t12ApeTFreeList1Z10AglTextureP10AglTexture(mgr->list, texture)) {
        if (texture->hash == key.hash) {
            return texture;
        }
    }
    return 0;
}

/* The live texture with the hash of this key, or null. */
static __inline__ AglTexture *FindTextureByKey(const ApeHashStr &key)
{
    AglTDeferredMgr *mgr;
    AglTexture *texture;

    mgr = _t15AglTDeferredMgr1Z10AglTexture$s_pInst;
    if (mgr->list == 0) {
        CreateTextureList(mgr);
    }
    texture = FindInTextures(mgr, key);
    if (texture != 0) {
        texture = texture->refCount > 0 ? texture : 0;
    }
    return texture;
}

/* The live texture with this key, or null; a zero hash means none. */
static __inline__ AglTexture *FindTexture(const ApeHashStr &key)
{
    if (key.hash == 0) {
        return 0;
    }
    return FindTextureByKey(key);
}

/* The texture with this hash, or the default one. */
static __inline__ AglTexture *GetTexture(unsigned int hash)
{
    ApeHashStr key(hash);
    AglTexture *texture = FindTexture(key);

    if (texture == 0) {
        texture = GetDefault__13AglTextureMgrQ213AglTextureMgr18DefaultTextureType(0);
    }
    return texture;
}

static __inline__ void Set(AVec4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ void ToVec4(AVec4 *out, const ApeRGBA *c)
{
    Set(out, c->r * (1.0f / 255.0f), c->g * (1.0f / 255.0f), c->b * (1.0f / 255.0f), c->a * (1.0f / 255.0f));
}

static __inline__ void SetColor(Color4 *out, const AVec4 &c)
{
    out->x = c.x;
    out->y = c.y;
    out->z = c.z;
    out->w = c.w;
}

/* The blend register for a mode. */
static __inline__ unsigned long long BlendRegister(int mode)
{
    unsigned long long alpha;

    switch (mode) {
    case 0:
    case 1:
    default:
        alpha = 0x8000000064ULL;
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
    return alpha;
}

static __inline__ void SetAlpha(RenderState *state, unsigned long long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

static __inline__ unsigned char IsDepthWritten(const RenderState *state)
{
    return state->u.mode & 1;
}

static __inline__ int GetDepthTest(const RenderState *state)
{
    return (int)(state->u.mode >> 1);
}

/* The two branches cut the depth test to 16 bits in two ways. The retail code differs there too: when the
   depth test is set, it masks with 0xFFFF in the first branch and with 3 in the other. */
static __inline__ void UpdateTest(RenderState *state)
{
    if (IsDepthWritten(state)) {
        state->test = 0x10000 | (unsigned long long)(unsigned short)GetDepthTest(state) << 17;
    } else {
        state->test = 0x11001 | (unsigned long long)(GetDepthTest(state) & 0xFFFF) << 17;
    }
}

static __inline__ void SetDepthWrite(RenderState *state, bool write)
{
    state->u.bits.depthWrite = write;
    UpdateTest(state);
}

static __inline__ void SetDepthTest(RenderState *state, int test)
{
    state->u.bits.depthTest = test;
    UpdateTest(state);
}

extern "C" void Serialize__15AglMaterialBaseRQ33IFF8Material6Header(AglMaterial *self, Header &header)
{
    AglTexture *texture;
    RenderState *state;
    int mode;
    int cull;
    int wrapU;
    int wrapV;

    self->hash = header.hash;
    texture = GetTexture(header.textureHash);
    AddTexture__15AglMaterialBaseP10AglTexture(self, texture);
    {
        AVec4 specular;
        AVec4 diffuse;

        ToVec4(&diffuse, &header.diffuse);
        SetColor(&self->diffuse, diffuse);
        ToVec4(&specular, &header.specular);
        SetColor(&self->specular, specular);
    }
    state = &self->state;
    self->specularPower = header.specularPower;
    if (header.blend < 5) {
        mode = D_FE_00108C28[header.blend];
    } else {
        EeBreak();
        mode = D_FE_00108C28[0];
    }
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, mode);
    SetAlpha(state, BlendRegister(mode));
    if (header.cull < 3) {
        cull = D_FE_00108C40[header.cull];
    } else {
        EeBreak();
        cull = D_FE_00108C40[0];
    }
    state->u.half.cull = cull;
    if (header.wrapU < 3) {
        wrapU = D_FE_00108C50[header.wrapU];
    } else {
        EeBreak();
        wrapU = D_FE_00108C50[0];
    }
    if (header.wrapV < 3) {
        wrapV = D_FE_00108C50[header.wrapV];
    } else {
        EeBreak();
        wrapV = D_FE_00108C50[0];
    }
    texture->vtbl->setWrapMode((char *)texture + texture->vtbl->wrapDelta, wrapU, wrapV, 0);
    self->visible = header.flags >> 1;
    self->light = header.flags;
    self->fog = header.flags >> 2;
    SetDepthWrite(state, (header.flags >> 4) & 1);
    SetDepthTest(state, header.flags & 8 ? 2 : 1);
    switch (header.sortLayer) {
    case 0:
    case 1:
    default:
        self->sortLayer = 0;
        break;
    case 40:
        self->sortLayer = 1;
        break;
    case 48:
        self->sortLayer = 3;
        break;
    case 56:
        self->sortLayer = 4;
        break;
    case 44:
        self->sortLayer = 2;
        break;
    case 46:
        self->sortLayer = 6;
        break;
    case 64:
        self->sortLayer = 5;
        break;
    case 80:
        self->sortLayer = 5;
        break;
    case 96:
        self->sortLayer = 5;
        break;
    case 102:
        self->sortLayer = 7;
        break;
    }
    self->shader = Serialize__19AglShaderProfileMgrP11AglMaterialRQ33IFF8Material6Header(self, header);
}
