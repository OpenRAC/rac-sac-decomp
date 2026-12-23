/* Render__11AglTopologyR23AglTopologyRenderParams -- 420 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the topology for drawing: prepares the light's shader data, draws the
 * shadow caster when shadows are on, then adds every sub-mesh whose layer is
 * enabled in the render parameters.
 */

typedef unsigned int u32;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct ApeBaseObj {
    short refCount;                 /* 0x00 */
    u32 type : 6;                   /* 0x02 */
    u32 id : 22;                    /* 0x04 */
    u32 flags : 4;
    void *tag;                      /* 0x08 */
    const VMethod *vtbl;            /* 0x0C */
} ApeBaseObj;

typedef struct AglSubMesh {
    char pad_00[0x48];
    unsigned char layer;            /* 0x48 */
} AglSubMesh;

typedef struct AglMaterial AglMaterial;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;               /* 0x00 */
    AglMaterial *material;          /* 0x04 */
} AglTopologySlot;

typedef struct Sphere {
    float x, y, z;                  /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct AglTopology {
    ApeBaseObj base;                /* 0x000 */
    AglTopologySlot slots[32];      /* 0x010 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char castsShadow : 1;  /* 0x112 */
    unsigned char discShadow : 1;
    unsigned char drawWithShadow : 1;
    unsigned char flag3 : 1;
    char pad_113[0xD];
    Sphere sphere;                  /* 0x120 */
    u32 nameHash;                   /* 0x130 */
    float shadowLength;             /* 0x134 */
    void *shadowCaster;             /* 0x138 */
    u32 field13C;                   /* 0x13C */
} __attribute__((aligned(16))) AglTopology;

typedef struct AglRenderLightShaderData AglRenderLightShaderData;

typedef struct AMtx {
    float m[4][4];
} AMtx;

typedef struct AglTopologyRenderParams {
    AMtx world;                     /* 0x00 */
    void *light;                    /* 0x40 */
    unsigned char unk_44;           /* 0x44 */
    unsigned char alpha;            /* 0x45 */
    unsigned char blendMode;        /* 0x46 */
    unsigned char flag47_0 : 1;     /* 0x47 */
    unsigned char flag47_1 : 1;
    unsigned char flag47_2 : 1;
    unsigned char castShadow : 1;
    int unk_48;                     /* 0x48 */
    u32 layerMask;                  /* 0x4C */
    char pad_50[0xC];
    AglRenderLightShaderData *lightData;    /* 0x5C */
} __attribute__((aligned(16))) AglTopologyRenderParams;

typedef struct AglRenderBuffer {
    int index;                      /* 0x00 */
    u32 size;                       /* 0x04 */
    u32 buffers[2];                 /* 0x08 */
    u32 current;                    /* 0x10 */
} AglRenderBuffer;

extern AglRenderBuffer _15AglRenderBuffer$s_renderBuf;
extern unsigned long long D_FE_00225398;

extern u32 ApeAlign__H1ZUi_X01Ui_X01(u32 value, u32 alignment);
extern void CreateShaderData__24AglRenderLightShaderDataP8AglLightRC4AMtx(AglRenderLightShaderData *self, void *light, const AMtx *world);
extern void Render__15AglShadowCasterRC23AglTopologyRenderParamsf(void *self, const AglTopologyRenderParams *params, float radius);
extern void AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(AglSubMesh *mesh, AglTopologyRenderParams *params, AglMaterial *material);

/* Takes a block from the current render buffer. */
static __inline__ void *AllocRender(u32 size)
{
    u32 bytes = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    u32 block = _15AglRenderBuffer$s_renderBuf.current;

    _15AglRenderBuffer$s_renderBuf.current = block + bytes;
    return (void *)block;
}

static __inline__ unsigned char CastsShadow(const AglTopologyRenderParams *params)
{
    return params->castShadow;
}

static __inline__ int HasFlag(u32 mask, u32 flag)
{
    return (mask & flag) != 0;
}

/* The sub-mesh of a slot. */
static __inline__ AglSubMesh *GetMesh(AglTopology *self, u32 i)
{
    AglTopologySlot *slot = &self->slots[i];

    return slot->mesh;
}

void Render__11AglTopologyR23AglTopologyRenderParams(AglTopology *self, AglTopologyRenderParams *params)
{
    u32 i;

    if (params->light != 0) {
        params->lightData = AllocRender(4);
        CreateShaderData__24AglRenderLightShaderDataP8AglLightRC4AMtx(params->lightData, params->light, &params->world);
    }
    if (self->shadowCaster != 0 && CastsShadow(params) && !(D_FE_00225398 & (1LL << 36))) {
        Render__15AglShadowCasterRC23AglTopologyRenderParamsf(self->shadowCaster, params, self->sphere.radius);
        if (!self->drawWithShadow) {
            return;
        }
        if (params->alpha < 0xFF) {
            params->blendMode = 5;
        } else {
            params->blendMode = 6;
        }
    }
    if (self->slotCount == 0) {
        return;
    }
    i = self->slotCount - 1;
    if (params->layerMask == 0xFFFFFFFF) {
        do {
            AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(GetMesh(self, i), params, self->slots[i].material);
        } while (i-- != 0);
    } else {
        do {
            AglSubMesh *mesh = GetMesh(self, i);

            if (HasFlag(params->layerMask, 1 << mesh->layer)) {
                AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(mesh, params, self->slots[i].material);
            }
        } while (i-- != 0);
    }
}
