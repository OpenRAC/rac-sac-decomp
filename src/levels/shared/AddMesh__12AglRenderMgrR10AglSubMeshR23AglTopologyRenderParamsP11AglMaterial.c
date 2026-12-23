/* AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial -- 692 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues a sub-mesh for drawing: fills a parameter block taken from the
 * render buffer and adds it to the render list chosen by the parameters, the
 * material or the opacity.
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

typedef struct AglMaterial {
    char pad_00[0x29];
    unsigned char renderList;               /* 0x29 */
    char pad_2A[0x50 - 0x2A];
    unsigned int unk_50 __attribute__((aligned(8)));  /* 0x50 */
    unsigned char unk_54 : 2;               /* 0x54 */
    unsigned char visible : 1;
    unsigned char unk_54b : 5;
    char pad_55[3];
    unsigned int flags;                     /* 0x58 */
} AglMaterial;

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
    } u;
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
} AglSubMeshRenderParams;

typedef struct AglRenderBuffer {
    int idx;                                /* 0x00 */
    unsigned int base;                      /* 0x04 */
    unsigned int slotA[6];                  /* 0x08: slotA[2] is the write position */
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
extern unsigned int ApeAlign__H1ZUi_X01Ui_X01(unsigned int value, unsigned int alignment);
extern void CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern void AddShaderData__26AglSubMeshRenderParamsBasePvUi(AglSubMeshRenderParams *self, void *data,
                                                            unsigned int count);

static __inline__ void *AglRenderBuffer_Alloc(unsigned int size)
{
    unsigned int aligned = ApeAlign__H1ZUi_X01Ui_X01(size, 0x10);
    unsigned int block = _15AglRenderBuffer$s_renderBuf.slotA[2];

    _15AglRenderBuffer$s_renderBuf.slotA[2] = block + aligned;
    return (void *)block;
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

static __inline__ unsigned char AglMaterial_IsVisible(const AglMaterial *self)
{
    return self->visible;
}

static __inline__ unsigned char AglTopologyRenderParams_ScaleMode(const AglTopologyRenderParams *self)
{
    return self->scaleMode;
}

static __inline__ unsigned int SelectRenderList(const AglTopologyRenderParams *topology, const AglMaterial *material)
{
    unsigned int alpha;

    if (topology->renderList != 0) {
        return topology->renderList;
    }
    alpha = topology->alpha;
    if (material->renderList != 0) {
        return material->renderList;
    }
    if (material->flags & 1) {
        return 3;
    }
    return (alpha != 0xFF) ? 3 : 0;
}

static __inline__ float MaxF(float a, float b)
{
    return (a - b >= 0.0f) ? a : b;
}

static __inline__ float AVec3_MaxElement(const AVec3 *self)
{
    float max = MaxF(self->x, self->y);

    max = MaxF(self->z, max);
    return max;
}

void AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(
    AglSubMesh *mesh, AglTopologyRenderParams *topology, AglMaterial *material)
{
    AglSubMeshRenderParams *params;
    AglRenderList *list;
    unsigned int listIndex;
    float maxScale;
    AVec3 scale;

    if (material == 0) {
        material = mesh->material;
        if (material == 0) {
            return;
        }
    }
    if (!AglMaterial_IsVisible(material)) {
        return;
    }

    params = AglRenderBuffer_Alloc(sizeof(AglSubMeshRenderParams));
    params->mesh = mesh;
    params->material = material;
    AMtx_Copy(&params->u.world, &topology->world);
    params->u.s.scaleMode = AglTopologyRenderParams_ScaleMode(topology);
    maxScale = 1.0f;
    if (AglTopologyRenderParams_ScaleMode(topology) == 2) {
        CalcScale__C4AMtxR5AVec3(&topology->world, &scale);
        maxScale = AVec3_MaxElement(&scale);
    }
    params->u.s.maxScale = maxScale;
    params->color = topology->color;
    params->unk_5C = topology->unk_4C;
    params->unk_48 = topology->unk_5C;
    params->unk_54 = 0;
    params->unk_55 = 0;
    params->unk_4C = 0;
    params->flag0 = topology->flag0;
    params->flag1 = topology->flag1;
    params->flag2 = topology->flag2;
    params->alpha = topology->alpha;
    params->lightMask = topology->lightMask;
    params->unk_60 = topology->unk_58;
    if (topology->shaderData != 0) {
        AddShaderData__26AglSubMeshRenderParamsBasePvUi(params, topology->shaderData, topology->shaderDataCount);
    }

    listIndex = SelectRenderList(topology, material);
    list = _16AglRenderListMgr$s_renderLists.lists[listIndex];
    list->vtable->addMesh((char *)list + list->vtable->offset, params, listIndex | (topology->priority << 8));
}
