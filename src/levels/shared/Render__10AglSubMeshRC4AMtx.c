/* Render__10AglSubMeshRC4AMtx -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Queues the sub-mesh for rendering, opaque and with the given transform.
 *
 * The retail code clears the whole sort word and then stores its first two bytes
 * again.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef struct AMtx {
    u128 row[4];                    /* 0x00 */
} AMtx;

struct AglMaterial;
struct AglSubMesh;

typedef struct AglTopologyRenderParams {
    AMtx localToWorld;              /* 0x00 */
    void *field_40;                 /* 0x40 */
    union {
        unsigned int all;
        struct {
            unsigned char field_44; /* 0x44 */
            unsigned char alpha;    /* 0x45 */
        } part;
    } sort;                         /* 0x44 */
    int field_48;                   /* 0x48 */
    int field_4C;                   /* 0x4C */
    int field_50;                   /* 0x50 */
    int field_54;                   /* 0x54 */
    unsigned char field_58;         /* 0x58 */
    unsigned char field_59;         /* 0x59 */
    int field_5C;                   /* 0x5C */
} AglTopologyRenderParams;

extern void AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(
    struct AglSubMesh *mesh, AglTopologyRenderParams *params, struct AglMaterial *material);

static __inline__ void CopyMatrix(AMtx *out, const AMtx *in)
{
    u128 r0 = in->row[0];
    u128 r1 = in->row[1];
    u128 r2 = in->row[2];
    u128 r3 = in->row[3];

    out->row[0] = r0;
    out->row[1] = r1;
    out->row[2] = r2;
    out->row[3] = r3;
}

static __inline__ void ConstructParams(AglTopologyRenderParams *params)
{
    params->field_40 = 0;
    params->sort.all = 0;
    params->field_4C = 0;
    params->field_50 = 0;
    params->field_54 = 0;
    params->field_58 = 0;
    params->field_59 = 0;
    params->field_5C = 0;
}

void Render__10AglSubMeshRC4AMtx(struct AglSubMesh *self, const AMtx *localToWorld)
{
    AglTopologyRenderParams params;

    ConstructParams(&params);
    CopyMatrix(&params.localToWorld, localToWorld);
    params.sort.part.field_44 = 0;
    params.sort.part.alpha = 0xFF;
    AddMesh__12AglRenderMgrR10AglSubMeshR23AglTopologyRenderParamsP11AglMaterial(self, &params, 0);
}
