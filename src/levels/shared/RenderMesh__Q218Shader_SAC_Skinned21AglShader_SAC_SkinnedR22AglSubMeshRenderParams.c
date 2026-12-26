/* RenderMesh__Q218Shader_SAC_Skinned21AglShader_SAC_SkinnedR22AglSubMeshRenderParams -- 1260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a skinned mesh: sets the pixel test for an opaque or a transparent mesh when it differs from the one that
 * is set, sends the matrices of the bones of the mesh, then the parameters, the colour, the two texture
 * registers, the environment matrix and the texture offset, and draws the mesh. A mesh with lights gets no
 * colour, a mesh more than 15 units from the camera gets no environment map.
 * The two scaled rows of the environment matrix are also stored in a temporary on the stack that is never read.
 *
 * The address of the parameters is a constant with a variable of its own, set before the packet starts. The
 * retail code loads the same number either way; with the number written in the call, the instructions that load the
 * first two arguments stand in the other order.
 */

/* Dot product of two vectors through the floating-point accumulator. */
static __inline__ float EeDot3(float ax, float ay, float az, float bx, float by, float bz)
{
    float r;

    __asm__("mula.s %1,%4\n\tmadda.s %2,%5\n\tmadd.s %0,%3,%6"
            : "=f"(r) : "f"(ax), "f"(ay), "f"(az), "f"(bx), "f"(by), "f"(bz));
    return r;
}

/* Single VU0 instructions on vector registers that the compiler allocates.
   A vfreg is a 128-bit integer whose uses in these helpers put it in a vector register.
   Loads and stores are plain C. */
typedef struct AVec3 { float x, y, z, w; } __attribute__((aligned(16))) AVec3;
typedef struct AMtx { AVec3 r[4]; } AMtx;
typedef unsigned int vfreg __attribute__((mode(TI)));

typedef struct VfMem { vfreg v; } VfMem;

/* A vector in memory, to and from a register: plain C, the compiler chooses lqc2 and sqc2.
   The value of a store is an EeVu... result; the address is that of an AVec3 or of a matrix row. */
static __inline__ vfreg EeVuLoad(const void *p)
{
    return ((const VfMem *)p)->v;
}

static __inline__ void EeVuStore(void *p, vfreg v)
{
    ((VfMem *)p)->v = v;
}

static __inline__ vfreg EeVuSub(vfreg a, vfreg b)
{
    vfreg r;

    __asm__("vsub.xyzw %0,%1,%2" : "=j"(r) : "j"(a), "j"(b));
    return r;
}

/* Every component of a times the x component of s. */
static __inline__ vfreg EeVuMulX(vfreg a, vfreg s)
{
    vfreg r;

    __asm__("vmulx.xyzw %0,%1,%2x" : "=j"(r) : "j"(a), "j"(s));
    return r;
}

/* The bits of a float in the x component of a vector register, by way of a general register.
   Two statements: the scheduler moves other instructions between them. */
static __inline__ vfreg EeVuFromFloat(float s)
{
    vfreg t;
    vfreg r;

    __asm__("mfc1 %0,%1" : "=d"(t) : "f"(s));
    __asm__("qmtc2.ni %1,%0" : "=j"(r) : "d"(t));
    return r;
}

/* The vector operators build their result in a temporary and assign it. */
static __inline__ void Assign(AVec3 *out, const AVec3 *v)
{
    EeVuStore(out, EeVuLoad(v));
}

static __inline__ void Scale(AVec3 *out, const AVec3 *a, float s)
{
    AVec3 t;

    EeVuStore(&t, EeVuMulX(EeVuLoad(a), EeVuFromFloat(s)));
    Assign(out, &t);
}

static __inline__ float Dot(const AVec3 *a, const AVec3 *b)
{
    return EeDot3(a->x, a->y, a->z, b->x, b->y, b->z);
}

typedef struct sceVif1Packet sceVif1Packet;
typedef struct AglMaterialAnim AglMaterialAnim;

typedef struct AglTexture {
    char pad_00[0x40];
    unsigned long tex0;                 /* 0x40 */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0x14];
    AglTexture *texture;                /* 0x14 */
    AglTexture *envMap;                 /* 0x18 */
    char pad_1C[0xC];
    unsigned char textureCount;         /* 0x28 */
    char pad_29[7];
    float r;                            /* 0x30 */
    float g;                            /* 0x34 */
    float b;                            /* 0x38 */
    char pad_3C[0x18];
    unsigned int flags;                 /* 0x54 */
    char pad_58[0x38];
    AglMaterialAnim *anim;              /* 0x90 */
} AglMaterial;

typedef struct BoneList {
    unsigned char count;                /* 0x00 */
    unsigned char bones[1];             /* 0x01 */
} BoneList;

typedef struct AglSubMesh {
    char pad_00[0x40];
    BoneList *boneList;                 /* 0x40 */
} AglSubMesh;

typedef struct Row {
    int x;                              /* 0x00 */
    int y;                              /* 0x04 */
    int z;                              /* 0x08 */
    int w;                              /* 0x0C */
} Row;

typedef struct BoneMtx {
    Row rows[4];                        /* 0x00 */
} BoneMtx;

typedef struct AglRGB {
    unsigned char r;                    /* 0x00 */
    unsigned char g;                    /* 0x01 */
    unsigned char b;                    /* 0x02 */
} AglRGB;

typedef struct AglSubMeshRenderParams {
    AMtx mtx;                           /* 0x00 */
    AglSubMesh *mesh;                   /* 0x40 */
    AglMaterial *material;              /* 0x44 */
    void *lights;                       /* 0x48 */
    char pad_4C[4];
    BoneMtx *bones;                     /* 0x50 */
    char pad_54[2];
    unsigned char opacity;              /* 0x56 */
    AglRGB color;                       /* 0x57 */
} AglSubMeshRenderParams;

typedef struct AglCamera {
    AMtx envMtx;                        /* 0x00 */
    AMtx mtx;                           /* 0x40 */
} AglCamera;

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union ColorRegs {
    int i[4];
    u128 q;
} ColorRegs;

typedef union TexRegs {
    unsigned long tex0[2];
    vfreg q;
} TexRegs;

typedef struct Bool {
    unsigned char value;                /* 0x00 */
} Bool;

#define PACKET ((sceVif1Packet *)0x70000010)
#define UV_OFFSET ((AVec3 *)0x700001B0)

extern unsigned char D_FE_00251F58;
extern const AglCamera D_FE_00225740;

extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern AVec3 *CalcScale__C4AMtxR5AVec3(const AMtx *self, AVec3 *scale);
extern void CalcUVTrans__15AglMaterialAnimR5AVec4(AglMaterialAnim *self, AVec3 *offset);
extern void aglPs2RenderBeginState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void aglPs2RenderSetState__FP13sceVif1PacketUiUl(sceVif1Packet *packet, unsigned int reg, unsigned long value);
extern void aglPs2RenderEndState__FP13sceVif1Packet(sceVif1Packet *packet);
extern void sceVif1PkCnt(sceVif1Packet *packet, unsigned int opt);
extern void sceVif1PkAddCode(sceVif1Packet *packet, unsigned int code);
extern void *sceVif1PkReserve(sceVif1Packet *packet, unsigned int words);
extern void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned short addr, unsigned int cmd, unsigned int cl, unsigned int wl);
extern void sceVif1PkAddUpkData128N(sceVif1Packet *packet, const void *data, unsigned int count);
extern void sceVif1PkAddUpkData128(sceVif1Packet *packet, vfreg data);
extern void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
extern void sceVif1PkAddData(sceVif1Packet *packet, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(AglSubMesh *mesh, AglSubMeshRenderParams *params);

static __inline__ float LengthSq(const AVec3 *v)
{
    return Dot(v, v);
}

static __inline__ float Max(float a, float b)
{
    return a - b >= 0.0f ? a : b;
}

/* Sets the pixel test of both drawing contexts. */
static __inline__ void SetPixelTest(unsigned long test)
{
    aglPs2RenderBeginState__FP13sceVif1Packet(PACKET);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(PACKET, 0x47, test);
    aglPs2RenderSetState__FP13sceVif1PacketUiUl(PACKET, 0x48, test);
    aglPs2RenderEndState__FP13sceVif1Packet(PACKET);
}

static __inline__ void CopyRow(Row *out, const Row *in)
{
    int x = in->x;
    int y = in->y;
    int z = in->z;
    int w = in->w;

    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ float DistanceSq(const AVec3 *a, const AVec3 *b)
{
    AVec3 offset;

    EeVuStore(&offset, EeVuSub(EeVuLoad(a), EeVuLoad(b)));
    return LengthSq(&offset);
}

static __inline__ unsigned long GetFlags(const AglMaterial *material)
{
    return material->flags;
}

/* Whether the material takes light and there are lights. */
static __inline__ Bool IsLit(const AglSubMeshRenderParams *params)
{
    Bool lit;

    lit.value = (unsigned char)GetFlags(params->material) & 1 && params->lights != 0;
    return lit;
}

/* Sends the matrices of the bones that the mesh uses. */
static __inline__ void SendBones(const BoneList *list, const AglSubMeshRenderParams *params)
{
    unsigned int count;
    unsigned char rows;
    const unsigned char *bones;
    Row *out;
    unsigned int i;

    sceVif1PkAddCode(PACKET, 0);
    count = list->count;
    rows = count * 4;
    sceVif1PkAddCode(PACKET, 0x01000404);
    sceVif1PkAddCode(PACKET, (rows << 16) | 0x6C0002C0);
    out = sceVif1PkReserve(PACKET, count * 16);
    bones = list->bones;
    i = 0;
    do {
        const Row *in = params->bones[bones[i]].rows;
        unsigned int next = i + 1;
        int j;

        for (j = 4; j != 0; j--) {
            CopyRow(out, in);
            out++;
            in++;
        }
        i = next;
    } while (i < count);
}

/* The colour of the material times that of the parameters, 128 for full brightness. */
static __inline__ void SetColor(ColorRegs *regs, const AglRGB *color, const AglMaterial *material)
{
    float r = color->r * (1.0f / 255.0f);
    float g = color->g * (1.0f / 255.0f);
    float b = color->b * (1.0f / 255.0f);

    regs->i[0] = (int)(material->r * r * 128.0f);
    regs->i[1] = (int)(material->g * g * 128.0f);
    regs->i[2] = (int)(material->b * b * 128.0f);
}

void RenderMesh__Q218Shader_SAC_Skinned21AglShader_SAC_SkinnedR22AglSubMeshRenderParams(void *self, AglSubMeshRenderParams *params)
{
    ColorRegs color;
    TexRegs regs;
    AMtx mtx;
    unsigned char lit;
    unsigned int address;               /* of the parameters in the memory of the vector unit */

    if (params->opacity < 0xF0) {
        if (D_FE_00251F58) {
            D_FE_00251F58 = 0;
            SetPixelTest(0x51001);
        }
    } else if (!D_FE_00251F58) {
        D_FE_00251F58 = 1;
        SetPixelTest(0x50002);
    }
    if (params->material->anim != 0) {
        CalcUVTrans__15AglMaterialAnimR5AVec4(params->material->anim, UV_OFFSET);
    } else {
        ((float *)0x700001B0)[0] = 0.0f;
        ((float *)0x700001B0)[1] = 0.0f;
    }
    address = 0x8000;                   /* the start of the current buffer */
    sceVif1PkCnt(PACKET, 0);
    {
        const BoneList *list = params->mesh->boneList;

        sceVif1PkAddCode(PACKET, 0x10000000);
        SendBones(list, params);
    }
    lit = IsLit(params).value;
    *(int *)&params->mtx.r[3].w = lit;
    color.q = 0;
    if (!lit)
        SetColor(&color, &params->color, params->material);
    color.i[3] = (params->opacity + 1) >> 1;
    regs.tex0[0] = params->material->texture->tex0;
    regs.tex0[1] = params->material->textureCount > 1 ? params->material->envMap->tex0 : 0;
    Mul__4AMtxRC4AMtxT1(&mtx, &params->mtx, &D_FE_00225740.envMtx);
    Scale(&mtx.r[0], &mtx.r[0], 0.5f);
    Scale(&mtx.r[1], &mtx.r[1], -0.5f);
    if (DistanceSq(&D_FE_00225740.mtx.r[3], &params->mtx.r[3]) > 225.0f)
        regs.tex0[1] = 0;
    {
        AVec3 scale;

        CalcScale__C4AMtxR5AVec3(&params->mtx, &scale);
        params->mtx.r[2].w = 1.0f / Max(scale.z, Max(scale.x, scale.y));
    }
    sceVif1PkOpenUpkCode(PACKET, address, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(PACKET, params, 4);
    sceVif1PkAddUpkData128(PACKET, color.q);
    sceVif1PkAddUpkData128(PACKET, regs.q);
    sceVif1PkAddUpkData128N(PACKET, &mtx, 3);
    sceVif1PkAddUpkData128(PACKET, *(vfreg *)UV_OFFSET);
    sceVif1PkCloseUpkCode(PACKET);
    sceVif1PkAddData(PACKET, 0x14000004);
    sceVif1PkAddData(PACKET, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
