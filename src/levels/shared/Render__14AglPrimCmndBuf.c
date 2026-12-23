/* Render__14AglPrimCmndBuf -- 912 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays back the recorded commands: sets matrices, materials, textures and
 * scissor rectangles and draws the vertex ranges until the end of the list.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                /* 0x00 */
} AMtx;

typedef struct AMtx44 {
    u128 row[4];                /* 0x00 */
} AMtx44;

typedef struct AgxBuffer {
    void *data;                 /* 0x00 */
    unsigned int flags;         /* 0x04 */
} AgxBuffer;

typedef struct ApeRect {
    unsigned short x;           /* 0x00 */
    unsigned short y;           /* 0x02 */
    unsigned short w;           /* 0x04 */
    unsigned short h;           /* 0x06 */
} ApeRect;

typedef struct AglPrimCmndBuf {
    char *base;                 /* 0x00 */
    char *end;                  /* 0x04 */
    char pad_08[4];
    char *read;                 /* 0x0C */
    char *write;                /* 0x10 */
    AgxBuffer blocks[1];        /* 0x14 */
    unsigned short blockCount;  /* 0x1C */
    unsigned char writeBlock;   /* 0x1E */
    unsigned char readBlock;    /* 0x1F */
} AglPrimCmndBuf;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;                /* 0x00 */
    short index;                /* 0x02 */
    void (*func)();             /* 0x04 */
} VMethod;

typedef struct AglShader {
    char pad_00[8];
    const VMethod *vtbl;        /* 0x08 */
} AglShader;

typedef struct AglShaderProfile {
    const char *name;           /* 0x00 */
    char pad_04[4];
    AglShader **shaders;        /* 0x08 */
    char pad_0C[0x10];
    const VMethod *vtbl;        /* 0x1C */
} AglShaderProfile;

typedef struct AglTexture {
    char pad_00[0x38];
    char agxTexture[0x80];      /* 0x38 */
    unsigned short filterMin;   /* 0xB8 */
    unsigned short filterMag;   /* 0xBA */
    unsigned short filterMip;   /* 0xBC */
    unsigned short wrapU;       /* 0xBE */
    unsigned short wrapV;       /* 0xC0 */
} AglTexture;

typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglMaterial {
    char pad_00[0xC];
    const VMethod *vtbl;        /* 0x0C */
    AglShaderProfile *profile;  /* 0x10 */
    AglTexture *texture[5];     /* 0x14 */
    unsigned char numTexture;   /* 0x28 */
    char pad_29[0x67];
    AglMaterialAnim *anim;      /* 0x90 */
} AglMaterial;

struct AgxState {
    char pad_00[0x70];
    AglMaterial *material;      /* 0x70 */
};

enum {
    CMND_PROJ_MATRIX,
    CMND_WTOC_MATRIX,
    CMND_LTOW_MATRIX,
    CMND_LTOC_MATRIX,
    CMND_MATERIAL,
    CMND_NOP,
    CMND_TEXTURE,
    CMND_SCISSOR,
    CMND_DRAW,
    CMND_END_LIST,
    CMND_END_BUFFER
};

extern struct AgxState g_agx;
extern AglTexture *D_FE_00226A04;
extern const char D_FE_001297F0[];

extern void *GetNULL__26AglSubMeshRenderParamsBase(void);
extern void *GetVertexDecl__10AglPrimMgrb(int enable);
extern void agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(void *buffer, void *decl, unsigned int a, unsigned int b);
extern char *ApeAlign__H1ZPc_X01Ui_X01(char *addr, unsigned int align);
extern unsigned char PeekCommand__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern char *GetCommand__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AMtx44 *GetProjMatrix__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AMtx *GetWtoCMatrix__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AMtx *GetLtoWMatrix__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AMtx *GetLtoCMatrix__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AglMaterial *GetMaterial__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern AglTexture *GetTexture__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern ApeRect *GetScissor__14AglPrimCmndBuf(AglPrimCmndBuf *self);
extern void GetDrawParams__14AglPrimCmndBufRUiR11AgxPrimTypeT1(AglPrimCmndBuf *self, unsigned int *count, int *primType,
                                                               unsigned int *start);
extern void Mul__6AMtx44RC4AMtxRC6AMtx44(AMtx44 *self, const AMtx *a, const AMtx44 *b);
extern void SetLocalToWorld__14AglPrimCmndBufRC4AMtxP6AMtx44(AglPrimCmndBuf *self, const AMtx *localToWorld,
                                                             AMtx44 *worldToScreen);
extern void SetLocalToCamera__14AglPrimCmndBufRC4AMtxP6AMtx44(AglPrimCmndBuf *self, const AMtx *localToCamera,
                                                              AMtx44 *proj);
extern const char *Make__9ApeStringPCce(const char *format, ...);
extern void Update__15AglMaterialAnim(AglMaterialAnim *anim);
extern void AddRenderState__9AglShaderP11AglMaterial(AglShader *self, AglMaterial *material);
extern void agxTextureSamplerSet__FiR10AgxTexture(int index, void *sampler);
extern void agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(int index, unsigned short minFilter,
                                                             unsigned short magFilter, unsigned short mipFilter);
extern void agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(int index, unsigned short wrapS, unsigned short wrapT);
extern void agxSetScissor__Fiiii(int left, int top, int right, int bottom);
extern void agxDrawPrimitive__F11AgxPrimTypeUiUi(int type, unsigned int first, unsigned int count);
extern void agxVertexBufferClear__Fv(void);

static __inline__ char *AlignRead(AglPrimCmndBuf *self, unsigned int size, unsigned int align)
{
    char *p = self->read;

    if (self->end < p + size + align - 1)
        p = self->base;
    return ApeAlign__H1ZPc_X01Ui_X01(p, align);
}

static __inline__ void SetSamplerState(AglTexture *self, int index)
{
    agxTextureSamplerSet__FiR10AgxTexture(index, self->agxTexture);
    agxTextureSamplerSetFilter__Fi13AgxFilterModeN21(index, self->filterMin, self->filterMag, self->filterMip);
    agxTextureSamplerSetWrap__Fi14AgxAddressModeT1(index, self->wrapU, self->wrapV);
}

static __inline__ void AddMaterialState(AglMaterial *self)
{
    int i;

    if (self->anim != 0)
        Update__15AglMaterialAnim(self->anim);
    i = self->numTexture;
    i = i - 1;
    while (i != -1) {
        AglTexture *texture = self->texture[i];

        if (texture != 0)
            SetSamplerState(texture, i);
        i--;
    }
}

static __inline__ AglShader *SelectShader(AglShaderProfile *self, AglMaterial *material, void *params)
{
    return ((AglShader *(*)())self->vtbl[4].func)((char *)self + self->vtbl[4].delta, material, params);
}

static __inline__ const char *GetName(AglMaterial *self)
{
    return ((const char *(*)())self->vtbl[3].func)((char *)self + self->vtbl[3].delta);
}

static __inline__ void BeginMaterial(AglShader *self, AglMaterial *material)
{
    self->vtbl[2].func((char *)self + self->vtbl[2].delta, material);
    g_agx.material = material;
}

static __inline__ void EndMaterial(AglShader *self, AglMaterial *material)
{
    self->vtbl[4].func((char *)self + self->vtbl[4].delta, material);
}

void Render__14AglPrimCmndBuf(AglPrimCmndBuf *self)
{
    AMtx44 worldToScreen;
    void *params = GetNULL__26AglSubMeshRenderParamsBase();
    AMtx44 *proj;
    AglMaterial *material;
    AglShader *shader;
    int done;

    agxVertexBufferSet__FR9AgxBufferR13AgxVertexDeclUiUi(&self->blocks[self->readBlock], GetVertexDecl__10AglPrimMgrb(1), 0, 0);
    AlignRead(self, 0, 4);
    proj = 0;
    material = 0;
    shader = 0;
    done = 0;
    do {
        switch (PeekCommand__14AglPrimCmndBuf(self)) {
        case CMND_PROJ_MATRIX:
            proj = GetProjMatrix__14AglPrimCmndBuf(self);
            break;
        case CMND_WTOC_MATRIX:
            Mul__6AMtx44RC4AMtxRC6AMtx44(&worldToScreen, GetWtoCMatrix__14AglPrimCmndBuf(self), proj);
            break;
        case CMND_LTOW_MATRIX:
            SetLocalToWorld__14AglPrimCmndBufRC4AMtxP6AMtx44(self, GetLtoWMatrix__14AglPrimCmndBuf(self), &worldToScreen);
            break;
        case CMND_LTOC_MATRIX:
            SetLocalToCamera__14AglPrimCmndBufRC4AMtxP6AMtx44(self, GetLtoCMatrix__14AglPrimCmndBuf(self), proj);
            break;
        case CMND_MATERIAL: {
            AglMaterial *next = GetMaterial__14AglPrimCmndBuf(self);
            AglShader *selected = SelectShader(next->profile, next, params);
            AglShader *active;
            const char *profileName;

            if (material != 0)
                EndMaterial(shader, material);
            profileName = next->profile->name;
            Make__9ApeStringPCce(D_FE_001297F0, profileName, GetName(next));
            AddMaterialState(next);
            active = selected;
            if (active == 0)
                active = next->profile->shaders[0];
            AddRenderState__9AglShaderP11AglMaterial(active, next);
            BeginMaterial(active, next);
            material = next;
            shader = selected;
            break;
        }
        case CMND_TEXTURE: {
            AglTexture *texture = GetTexture__14AglPrimCmndBuf(self);

            SetSamplerState(texture, 0);
            D_FE_00226A04 = texture;
            break;
        }
        case CMND_SCISSOR: {
            ApeRect *rect = GetScissor__14AglPrimCmndBuf(self);

            agxSetScissor__Fiiii(rect->x, rect->y, rect->x + rect->w, rect->y + rect->h);
            break;
        }
        case CMND_DRAW: {
            unsigned int count;
            int primType;
            unsigned int start;

            GetDrawParams__14AglPrimCmndBufRUiR11AgxPrimTypeT1(self, &count, &primType, &start);
            agxDrawPrimitive__F11AgxPrimTypeUiUi(primType, count, start);
            break;
        }
        case CMND_END_LIST:
            done = 1;
            GetCommand__14AglPrimCmndBuf(self);
            break;
        case CMND_END_BUFFER:
            return;
        case CMND_NOP:
        default:
            break;
        }
    } while (!done);
    if (material != 0)
        EndMaterial(shader, material);
    agxVertexBufferClear__Fv();
}
