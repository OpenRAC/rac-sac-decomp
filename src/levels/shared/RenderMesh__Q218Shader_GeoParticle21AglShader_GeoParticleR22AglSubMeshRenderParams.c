/* RenderMesh__Q218Shader_GeoParticle21AglShader_GeoParticleR22AglSubMeshRenderParams -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts the particle color to floats, logs a "not coded" diagnostic the first
 * time it is called and draws the sub-mesh.
 *
 * The retail code stores the converted color and never reads it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/RenderMesh__Q212Shader_Decal15AglShader_DecalR22AglSubMeshRenderParams.c.
 */

struct ApeLog;
struct AglSubMesh;

typedef struct AVec4 {
    float x;
    float y;
    float z;
    float w;
} AVec4;

typedef struct AglColor {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
} AglColor;

typedef struct AglSubMeshRenderParams {
    unsigned char pad_00[0x40];
    struct AglSubMesh *mesh;        /* 0x40 */
    unsigned char pad_44[8];
    AglColor *color;                /* 0x4C */
} AglSubMeshRenderParams;

extern signed char D_FE_00251C4F;
extern struct ApeLog D_FE_00135148;
extern const char D_FE_00137468[];
extern const char D_FE_00137498[];

extern void Printf__6ApeLogPCce(struct ApeLog *log, const char *format, ...);
extern void DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(struct AglSubMesh *self, AglSubMeshRenderParams *params);

static __inline__ void ColorToVec4(AVec4 *out, const AglColor *color)
{
    out->x = color->r * (1.0f / 255.0f);
    out->y = color->g * (1.0f / 255.0f);
    out->z = color->b * (1.0f / 255.0f);
    out->w = color->a * (1.0f / 255.0f);
}

void RenderMesh__Q218Shader_GeoParticle21AglShader_GeoParticleR22AglSubMeshRenderParams(void *self, AglSubMeshRenderParams *params)
{
    AVec4 color;

    ColorToVec4(&color, params->color);
    if (!D_FE_00251C4F) {
        D_FE_00251C4F = 1;
        Printf__6ApeLogPCce(&D_FE_00135148, D_FE_00137468, 0xA1, D_FE_00137498);
    }
    DrawMesh__10AglSubMeshR22AglSubMeshRenderParams(params->mesh, params);
}
