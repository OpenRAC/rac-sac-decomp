/* GetMaterial__10ApeGeomDefUiUi -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the material of one mesh of a level of detail: the one that overrides it
 * in the topology, or else the mesh's own.
 */

typedef struct AglMaterial AglMaterial;

typedef struct AglSubMesh {
    char pad_00[0x10];
    AglMaterial *material;                  /* 0x10 */
} AglSubMesh;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;                       /* 0x00 */
    AglMaterial *material;                  /* 0x04 */
} AglTopologySlot;

typedef struct AglTopology {
    char pad_00[0x10];
    AglTopologySlot slots[32];              /* 0x10 */
} AglTopology;

typedef struct ApeGeomLOD {
    AglTopology *topology;                  /* 0x00 */
    float distance;                         /* 0x04 */
} ApeGeomLOD;

typedef struct ApeGeomDef {
    char pad_00[0x7C];
    ApeGeomLOD lods[4];                     /* 0x7C */
} ApeGeomDef;

static __inline__ ApeGeomLOD *GetLOD(ApeGeomDef *self, unsigned int index)
{
    return &self->lods[index];
}

static __inline__ AglSubMesh *GetMesh(const AglTopologySlot *slot)
{
    return slot->mesh;
}

static __inline__ AglMaterial *GetOverride(const AglTopologySlot *slot)
{
    return slot->material;
}

static __inline__ AglMaterial *GetSlotMaterial(const AglTopology *self, unsigned int mesh)
{
    return GetOverride(&self->slots[mesh]) != 0 ? GetOverride(&self->slots[mesh])
                                                : GetMesh(&self->slots[mesh])->material;
}

AglMaterial *GetMaterial__10ApeGeomDefUiUi(ApeGeomDef *self, unsigned int lod, unsigned int mesh)
{
    return GetSlotMaterial(GetLOD(self, lod)->topology, mesh);
}
