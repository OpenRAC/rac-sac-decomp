/* AddMesh__19AglRenderListOpaqueR22AglSubMeshRenderParamsUi -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the sort key from the sub-mesh's material and state fields and
 * forwards the mesh to the base render list. The unsigned argument is not
 * read; the key is computed from the sub-mesh record.
 */

typedef unsigned int AglRenderListSortKey;

extern void AddMesh__14AglIRenderListR22AglSubMeshRenderParamsG20AglRenderListSortKey(void *self, void *params, AglRenderListSortKey key);

struct AglSubMeshRenderParams {
    char pad_00[0x40];
    struct AglSubMeshMaterial *m_material;   /* 0x40 */
    struct AglSubMeshGeom *m_geom;           /* 0x44 */
};

struct AglSubMeshMaterial {
    char pad_00[0x3C];
    unsigned int m_sortBits;                 /* 0x3C */
};

struct AglSubMeshGeom {
    char pad_00[0x14];
    struct AglSubMeshState *m_state;         /* 0x14 */
    char pad_18[0x2C - 0x18];
    unsigned int m_layer;                    /* 0x2C */
};

struct AglSubMeshState {
    char pad_00[0xB4];
    unsigned int m_flags;                    /* 0xB4 */
};

void AddMesh__19AglRenderListOpaqueR22AglSubMeshRenderParamsUi(void *self, struct AglSubMeshRenderParams *params, unsigned int unused)
{
    struct AglSubMeshGeom *geom = params->m_geom;
    struct AglSubMeshState *state = geom->m_state;
    unsigned int flags = 0;
    AglRenderListSortKey key;

    if (state != 0) {
        flags = state->m_flags;
    }
    key = ((geom->m_layer & 0xFFF) << 14) | ((flags & 0xFF) << 6);
    key |= params->m_material->m_sortBits & 0x3F;
    AddMesh__14AglIRenderListR22AglSubMeshRenderParamsG20AglRenderListSortKey(self, params, key);
}
