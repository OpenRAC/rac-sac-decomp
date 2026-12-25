/* RenderMesh__Q212Shader_Debug15AglShader_DebugR22AglSubMeshRenderParams -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Uploads the render parameters and a flat colour, the given one or a
 * translucent yellow, through a VIF1 unpack packet and draws the sub-mesh.
 * The retail code also stores a second copy of the scaled colour that is never read.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AVec4 {
    float x;
    float y;
    float z;
    float w;
} AVec4;

typedef struct IVec4 {
    int x __attribute__((aligned(16)));
    int y;
    int z;
    int w;
} IVec4;

struct ApeRGBA;

typedef struct AglSubMeshRenderParams {
    char pad_00[0x40];
    void *mesh;                 /* 0x40 */
    char pad_44[0x8];
    const struct ApeRGBA *color; /* 0x4C */
} AglSubMeshRenderParams;

extern AVec4 *AsVec4__C7ApeRGBA(AVec4 *out, const struct ApeRGBA *self);
extern void sceVif1PkAddUpkData128(unsigned int fifo, u128 data);
extern void sceVif1PkCnt(unsigned int fifo, unsigned int count);
extern void sceVif1PkOpenUpkCode(unsigned int fifo, unsigned int a1, unsigned int a2,
                                 unsigned int a3, unsigned int a4);
extern void sceVif1PkAddUpkData128N(unsigned int fifo, void *data, unsigned int count);
extern void sceVif1PkCloseUpkCode(unsigned int fifo);
extern void sceVif1PkAddData(unsigned int fifo, unsigned int data);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(void *mesh,
                                                           struct AglSubMeshRenderParams *params);

static __inline__ void Set(AVec4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ void SetColor(AVec4 *v, const struct ApeRGBA *color)
{
    AVec4 given;

    AsVec4__C7ApeRGBA(&given, color);
    Set(v, given.x, given.y, given.z, given.w);
}

static __inline__ IVec4 ScaleColor(const AVec4 *color)
{
    return (IVec4){ (int)(color->x * 255.0f),
                    (int)(color->y * 255.0f),
                    (int)(color->z * 255.0f),
                    (int)(color->w * 128.0f) };
}

/* The four integers as one quadword. */
static __inline__ u128 AsQuadword(IVec4 v)
{
    return *(u128 *)&v;
}

void RenderMesh__Q212Shader_Debug15AglShader_DebugR22AglSubMeshRenderParams(
    void *self, AglSubMeshRenderParams *params)
{
    AVec4 color;

    color.x = 1.0f;
    color.y = 1.0f;
    color.z = 0.0f;
    color.w = 0.5f;
    if (params->color)
        SetColor(&color, params->color);
    sceVif1PkCnt(0x70000010, 0);
    sceVif1PkOpenUpkCode(0x70000010, 0x8000, 0x6C, 4, 4);
    sceVif1PkAddUpkData128N(0x70000010, params, 4);
    sceVif1PkAddUpkData128(0x70000010, AsQuadword(ScaleColor(&color)));
    sceVif1PkCloseUpkCode(0x70000010);
    sceVif1PkAddData(0x70000010, 0x14000004);
    sceVif1PkAddData(0x70000010, 0x17000000);
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
