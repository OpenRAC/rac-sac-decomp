/* RenderMesh__Q217Shader_SAC_EnvMap20AglShader_SAC_EnvMapR22AglSubMeshRenderParams -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws a mesh with an environment map: works out the texture matrix, sends its first three rows
 * with the matrix of the mesh and the two texture registers to the vector unit, then draws the
 * mesh. The retail code also stores the two scaled rows in a temporary that it never reads.
 */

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

typedef struct sceVif1Packet sceVif1Packet;

typedef struct AglTexture {
    char pad_00[0x40];
    unsigned long long tex0;            /* 0x40 */
} AglTexture;

typedef struct AglMaterial {
    char pad_00[0x14];
    AglTexture *texture;                /* 0x14 */
    AglTexture *envMap;                 /* 0x18 */
} AglMaterial;

typedef struct AglSubMesh AglSubMesh;

typedef struct AglSubMeshRenderParams {
    AMtx mtx;                           /* 0x00 */
    AglSubMesh *mesh;                   /* 0x40 */
    AglMaterial *material;              /* 0x44 */
} AglSubMeshRenderParams;

typedef union TexRegs {
    unsigned long long tex0[2];
    vfreg q;
} TexRegs;

extern const AMtx D_FE_00225740;
extern AMtx *Mul__4AMtxRC4AMtxT1(AMtx *out, const AMtx *a, const AMtx *b);
extern void sceVif1PkCnt(sceVif1Packet *packet, unsigned int opt);
extern void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned int addr, unsigned int cmd, unsigned int cl, unsigned int wl);
extern void sceVif1PkAddUpkData128N(sceVif1Packet *packet, const void *data, unsigned int count);
extern void sceVif1PkAddUpkData128(sceVif1Packet *packet, vfreg data);
extern void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
extern void sceVif1PkAddData(sceVif1Packet *packet, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(AglSubMesh *mesh, AglSubMeshRenderParams *params);

void RenderMesh__Q217Shader_SAC_EnvMap20AglShader_SAC_EnvMapR22AglSubMeshRenderParams(void *self, AglSubMeshRenderParams *params)
{
    TexRegs regs;
    AMtx mtx;

    regs.tex0[0] = params->material->texture->tex0;
    regs.tex0[1] = params->material->envMap->tex0;
    Mul__4AMtxRC4AMtxT1(&mtx, &params->mtx, &D_FE_00225740);
    Scale(&mtx.r[0], &mtx.r[0], 0.5f);
    Scale(&mtx.r[1], &mtx.r[1], -0.5f);
    sceVif1PkCnt(((sceVif1Packet *)0x70000010), 0);
    sceVif1PkOpenUpkCode(((sceVif1Packet *)0x70000010), 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(((sceVif1Packet *)0x70000010), params, 4);
    sceVif1PkAddUpkData128(((sceVif1Packet *)0x70000010), regs.q);
    sceVif1PkAddUpkData128N(((sceVif1Packet *)0x70000010), &mtx, 3);
    sceVif1PkCloseUpkCode(((sceVif1Packet *)0x70000010));
    sceVif1PkAddData(((sceVif1Packet *)0x70000010), 0x14000004);
    sceVif1PkAddData(((sceVif1Packet *)0x70000010), 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
