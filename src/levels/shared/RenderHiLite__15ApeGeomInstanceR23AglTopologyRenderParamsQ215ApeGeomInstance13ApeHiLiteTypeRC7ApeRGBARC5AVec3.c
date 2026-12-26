/* RenderHiLite__15ApeGeomInstanceR23AglTopologyRenderParamsQ215ApeGeomInstance13ApeHiLiteTypeRC7ApeRGBARC5AVec3 -- 1348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues every mesh of a model to be drawn once more over itself in a plain colour, scaled by a factor: the
 * highlight around or over a selected model. The two materials for it are created on first use.
 *
 * Two things are never read: GetRenderState checks that the material exists, and the mesh counter is put back to
 * zero after it has passed it. No instruction is left of them. The retail code shows the check only in the early
 * copies of two addresses, those of the material's name and of the second material, and the counter only in the
 * constants that are made again for every mesh.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row0;                              /* 0x00 */
    u128 row1;                              /* 0x10 */
    u128 row2;                              /* 0x20 */
    u128 row3;                              /* 0x30 */
} AMtx;

typedef struct AVec3 {
    float x;
    float y;
    float z;
} AVec3;

typedef struct ApeRGBA {
    unsigned char c[4];
} ApeRGBA;

/* The render state of a material: depth and culling modes, GS register images. */
typedef struct RenderState {
    unsigned long flags;               /* 0x00 */
    union {
        unsigned long bits;            /* 0x08: bit 0 = depth write, then the depth test */
        struct {
            int depth;                      /* 0x08 */
            unsigned short cull;            /* 0x0C */
        } part;
    } mode;
    unsigned long alpha;               /* 0x10 */
    unsigned long pad_18;
    unsigned long test;                /* 0x20 */
} RenderState;

typedef struct AglMaterial {
    char pad_00[0x2C];
    int layerMask;                          /* 0x2C */
    char pad_30[0x28];
    RenderState state;                      /* 0x58 */
} AglMaterial;

/* A material that is created on first use. */
typedef struct MaterialRef {
    AglMaterial *material;
} MaterialRef;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterial *material;                  /* 0x10 */
} AglSubMesh;

typedef struct AglTopologyRenderParams {
    AMtx world;                             /* 0x00 */
    int unk_40;                             /* 0x40 */
    signed char priority;                   /* 0x44 */
    unsigned char alpha;                    /* 0x45 */
    unsigned char renderList;               /* 0x46 */
    unsigned char flag0 : 1;                /* 0x47 */
    unsigned char flag1 : 1;
    unsigned char flag2 : 1;
    unsigned char unk_47 : 1;
    unsigned char scaleMode : 3;
    unsigned char unk_47b : 1;
    ApeRGBA color;                          /* 0x48 */
    int unk_4C;                             /* 0x4C */
    unsigned int lightMask;                 /* 0x50 */
    void *shaderData;                       /* 0x54 */
    unsigned char unk_58;                   /* 0x58 */
    unsigned char shaderDataCount;          /* 0x59 */
    char pad_5A[2];
    int unk_5C;                             /* 0x5C */
} AglTopologyRenderParams;

typedef struct AglSubMeshRenderParams {
    union {
        AMtx world;                         /* 0x00 */
        struct {
            char pad_00[0x0C];
            unsigned int scaleMode;         /* 0x0C */
            char pad_10[0x0C];
            float maxScale;                 /* 0x1C */
        } s;
        struct {
            char pad_00[0x4C];
            void *shaderData;               /* 0x4C */
            unsigned long unk_50 : 35; /* 0x50 */
            unsigned long shaderDataSize : 4;
            unsigned long unk_54 : 25;
        } d;
        struct {
            char pad_00[0x40];
            AglSubMesh *mesh;                       /* 0x40 */
            AglMaterial *material;                  /* 0x44 */
            int unk_48;                             /* 0x48 */
            int unk_4C;                             /* 0x4C */
            unsigned int lightMask;                 /* 0x50 */
            unsigned char flag0 : 1;                /* 0x54 */
            unsigned char flag1 : 1;
            unsigned char flag2 : 1;
            unsigned char unk_54 : 4;
            unsigned char unk_54b : 1;
            unsigned char unk_55;                   /* 0x55 */
            unsigned char alpha;                    /* 0x56 */
            ApeRGBA color __attribute__((packed));  /* 0x57 */
            int unk_5C;                             /* 0x5C */
            unsigned char unk_60;                   /* 0x60 */
            char pad_61[0x70 - 0x61];
        } p;
    } u;
} AglSubMeshRenderParams;

typedef struct AglRenderBuffer {
    char pad_00[0x10];
    char *current;                          /* 0x10 */
    char *start;                            /* 0x14 */
    char *end;                              /* 0x18 */
} AglRenderBuffer;

typedef struct AglRenderListVTable {
    char pad_00[0x18];
    short offset;                           /* 0x18 */
    void (*addMesh)(void *self, AglSubMeshRenderParams *params, unsigned int key);  /* 0x1C */
} AglRenderListVTable;

typedef struct AglRenderList {
    char pad_00[0x34];
    AglRenderListVTable *vtable;            /* 0x34 */
} AglRenderList;

typedef struct AglRenderLists {
    int count;                              /* 0x00 */
    AglRenderList *lists[9];                /* 0x04 */
} AglRenderLists;

extern AglRenderBuffer _15AglRenderBuffer$s_renderBuf;
extern AglRenderLists _16AglRenderListMgr$s_renderLists;

typedef struct SubMeshEntry {
    AglSubMesh *mesh;                       /* 0x00 */
    int unk_04;                             /* 0x04 */
} SubMeshEntry;

typedef struct AglTopology {
    char pad_00[0x10];
    SubMeshEntry meshes[32];                /* 0x10 */
    unsigned short meshCount;               /* 0x110 */
} AglTopology;

typedef struct ApeGeomDef {
    char pad_00[0x7C];
    AglTopology *topology;                  /* 0x7C */
} ApeGeomDef;

typedef struct ApeGeomInstance {
    char pad_00[0xCC];
    ApeGeomDef *def;                        /* 0xCC */
} ApeGeomInstance;

typedef struct ApeHashStr {
    unsigned int hash;
    const char *text;
} ApeHashStr;

typedef struct Bool {
    unsigned char value;
} Bool;

extern const char D_FE_001345F8[];
extern MaterialRef D_FE_0010A6A8;
extern MaterialRef D_FE_0010A6AC;
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern AglMaterial *Create__14AglMaterialMgrRC10ApeHashStr(const ApeHashStr *name);
extern void SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(RenderState *state, int mode);
extern unsigned int GetPass2ALPHA__C14AglRenderState(const RenderState *state);
extern void SetPass2ALPHA__14AglRenderStateUi(RenderState *state, unsigned int value);
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern AVec3 *CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern AMtx *PreScale__4AMtxRC5AVec3(AMtx *self, const AVec3 *scale);
extern void *memcpy(void *dst, const void *src, unsigned int size);

extern void AddShaderData__26AglSubMeshRenderParamsBasePvUi(AglSubMeshRenderParams *self, void *data,
                                                            unsigned int count);

static __inline__ unsigned char WritesDepth(const RenderState *state)
{
    return state->mode.bits & 1;
}

static __inline__ void SetTest(RenderState *state)
{
    if (WritesDepth(state)) {
        state->test = 0x10000 | (unsigned long)((int)(state->mode.bits >> 1) & 0xFFFF) << 17;
    } else {
        state->test = 0x11001 | (unsigned long)((int)(state->mode.bits >> 1) & 0xFFFF) << 17;
    }
}

static __inline__ void EnableDepthWrite(RenderState *state)
{
    unsigned long bits = state->mode.bits & ~1UL;

    bits |= 1;
    state->mode.bits = bits;
    SetTest(state);
}

static __inline__ void DisableDepthWrite(RenderState *state)
{
    state->mode.bits &= ~1UL;
    SetTest(state);
}

static __inline__ void SetDepthTest(RenderState *state, unsigned int test)
{
    unsigned long bits = state->mode.bits & ~0x1FFFEUL;

    bits |= (unsigned long)test << 1;
    state->mode.bits = bits;
    SetTest(state);
}

/* Sets the first pass blending and keeps the second pass. */
static __inline__ void SetAlpha(RenderState *state, unsigned long alpha)
{
    unsigned int pass2 = GetPass2ALPHA__C14AglRenderState(state);

    state->alpha = alpha;
    SetPass2ALPHA__14AglRenderStateUi(state, pass2);
}

static __inline__ void SetBlend(RenderState *state, int mode, unsigned long alpha)
{
    SetBlendMode__18AglRenderStateBaseQ218AglRenderStateBase9BlendMode(state, mode);
    SetAlpha(state, alpha);
}

static __inline__ RenderState *GetRenderState(const MaterialRef *ref)
{
    int missing = ref == 0 || ref->material == 0;

    return &ref->material->state;
}

static __inline__ void CreateMaterial(MaterialRef *ref, const char *name)
{
    ApeHashStr key;

    key.hash = GenerateHash32__7ApeHashPCc(name);
    ref->material = Create__14AglMaterialMgrRC10ApeHashStr(&key);
}

static __inline__ Bool Contains(const AglRenderBuffer *self, const void *data)
{
    Bool result;

    result.value = (char *)data >= self->start && (char *)data < self->end;
    return result;
}

static __inline__ void *AllocData(AglRenderBuffer *self, unsigned int size)
{
    unsigned int aligned = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    char *data = self->current;

    self->current = data + aligned;
    return data;
}

static __inline__ void AddShaderData(AglSubMeshRenderParams *self, void *data, unsigned int size)
{
    AglRenderBuffer *buffer = &_15AglRenderBuffer$s_renderBuf;

    if (Contains(buffer, data).value) {
        self->u.d.shaderData = data;
        self->u.d.shaderDataSize = size;
    } else {
        void *copy = AllocData(buffer, size);

        self->u.d.shaderData = copy;
        self->u.d.shaderDataSize = size;
        memcpy(copy, data, size);
    }
}

static __inline__ void *AglRenderBuffer_Alloc(unsigned int size)
{
    unsigned int aligned = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    char *data = _15AglRenderBuffer$s_renderBuf.current;

    _15AglRenderBuffer$s_renderBuf.current = data + aligned;
    return data;
}

static __inline__ void AMtx_Copy(AMtx *self, const AMtx *other)
{
    u128 row0 = other->row0;
    u128 row1 = other->row1;
    u128 row2 = other->row2;
    u128 row3 = other->row3;

    self->row0 = row0;
    self->row1 = row1;
    self->row2 = row2;
    self->row3 = row3;
}

static __inline__ unsigned char AglTopologyRenderParams_ScaleMode(const AglTopologyRenderParams *self)
{
    return self->scaleMode;
}

static __inline__ float MaxF(float a, float b)
{
    return (a - b >= 0.0f) ? a : b;
}

static __inline__ float X(const AVec3 *v) { return v->x; }
static __inline__ float Y(const AVec3 *v) { return v->y; }
static __inline__ float Z(const AVec3 *v) { return v->z; }

static __inline__ float AVec3_MaxElement(const AVec3 *self)
{
    float max = MaxF(X(self), Y(self));

    max = MaxF(Z(self), max);
    return max;
}

static __inline__ float AglTopologyRenderParams_MaxScale(const AglTopologyRenderParams *self)
{
    AVec3 scale;

    CalcScale__C4AMtxR5AVec3(&self->world, &scale);
    return AVec3_MaxElement(&scale);
}

void RenderHiLite__15ApeGeomInstanceR23AglTopologyRenderParamsQ215ApeGeomInstance13ApeHiLiteTypeRC7ApeRGBARC5AVec3(
    ApeGeomInstance *self, AglTopologyRenderParams *topology, int type, const ApeRGBA *color, const AVec3 *grow)
{
    AglMaterial *material;
    ApeGeomDef *def;
    unsigned int i;

    if (D_FE_0010A6A8.material == 0) {
        CreateMaterial(&D_FE_0010A6A8, D_FE_001345F8);
        SetBlend(GetRenderState(&D_FE_0010A6A8), 0, 0x8000000064UL);
        EnableDepthWrite(GetRenderState(&D_FE_0010A6A8));
        GetRenderState(&D_FE_0010A6A8)->mode.part.cull = 1;
        D_FE_0010A6A8.material->layerMask = 0xFFF;
        CreateMaterial(&D_FE_0010A6AC, D_FE_001345F8);
        SetBlend(GetRenderState(&D_FE_0010A6AC), 3, 0x48);
        DisableDepthWrite(GetRenderState(&D_FE_0010A6AC));
        SetDepthTest(GetRenderState(&D_FE_0010A6AC), 2);
        GetRenderState(&D_FE_0010A6AC)->mode.part.cull = 0;
    }
    switch (type) {
    case 0:
    default:
        material = D_FE_0010A6A8.material;
        break;
    case 1:
        material = D_FE_0010A6AC.material;
        break;
    }
    def = self->def;
    i = def->topology->meshCount;
    while (1) {
        AglSubMesh *mesh;
        AglSubMeshRenderParams *params;
        AglRenderList *list;
        ApeRGBA data;
        float maxScale;

        if (i-- == 0) {
            i = 0;
            break;
        }
        mesh = (def->topology->meshes + i)->mesh;
        params = AglRenderBuffer_Alloc(sizeof(AglSubMeshRenderParams));
        params->u.p.mesh = mesh;
        params->u.p.material = material;
        AMtx_Copy(&params->u.world, &topology->world);
        params->u.s.scaleMode = AglTopologyRenderParams_ScaleMode(topology);
        maxScale = 1.0f;
        if (AglTopologyRenderParams_ScaleMode(topology) == 2) {
            maxScale = AglTopologyRenderParams_MaxScale(topology);
        }
        params->u.s.maxScale = maxScale;
        params->u.p.color = topology->color;
        params->u.p.unk_5C = topology->unk_4C;
        params->u.p.unk_48 = topology->unk_5C;
        params->u.d.shaderDataSize = 0;
        params->u.p.unk_55 = 0;
        params->u.p.unk_4C = 0;
        params->u.p.flag0 = topology->flag0;
        params->u.p.flag1 = topology->flag1;
        params->u.p.flag2 = topology->flag2;
        params->u.p.alpha = topology->alpha;
        params->u.p.lightMask = topology->lightMask;
        params->u.p.unk_60 = topology->unk_58;
        if (topology->shaderData != 0) {
            AddShaderData__26AglSubMeshRenderParamsBasePvUi(params, topology->shaderData, topology->shaderDataCount);
        }
        data = *color;
        AddShaderData(params, &data, sizeof(data));
        PreScale__4AMtxRC5AVec3(&params->u.world, grow);
        list = _16AglRenderListMgr$s_renderLists.lists[0];
        list->vtable->addMesh((char *)list + list->vtable->offset, params, 0);
    }
}
