/* GetMaterial__C11AglTopologyUi -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the material of one mesh of the topology: its own one when it is set,
 * else the material of the sub-mesh.
 * As in the retail code, the material is read once for the test and again for the result.
 */

struct AglMaterial;

typedef struct AglSubMesh {
    char pad_00[0x10];
    struct AglMaterial *material;   /* 0x10 */
} AglSubMesh;

typedef struct AglTopologySlot {
    AglSubMesh *mesh;               /* 0x00 */
    struct AglMaterial *material;   /* 0x04 */
} AglTopologySlot;

typedef struct AglTopology {
    char pad_00[0x10];
    AglTopologySlot slots[32];      /* 0x10 */
} AglTopology;

static __inline__ struct AglMaterial *Get(struct AglMaterial *const *reference)
{
    return *reference;
}

struct AglMaterial *GetMaterial__C11AglTopologyUi(const AglTopology *self, unsigned int index)
{
    return Get(&(self->slots + index)->material) != 0 ? Get(&(self->slots + index)->material) : (self->slots + index)->mesh->material;
}
