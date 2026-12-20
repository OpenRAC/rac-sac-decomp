/* AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Appends a submesh and its material to the topology's slot table, bumps the
 * slot count, and copies the topology's 0x13C word into the submesh.
 */

typedef struct AglTopology AglTopology;
struct AglSubMesh;
struct AglMaterial;

struct AglTopologySlot {
    void *mesh;                     /* 0x00: ApeTRefPtr<AglSubMesh> */
    void *material;                 /* 0x04: ApeTRefPtr<AglMaterial> */
};

struct AglTopology {
    unsigned char prefix[0x10];
    struct AglTopologySlot slots[32]; /* 0x10 */
    unsigned short slotCount;       /* 0x110 */
    unsigned char gap112[0x13C - 0x112];
    unsigned int field13C;          /* 0x13C */
};

struct AglSubMeshTail {
    unsigned char pad[0x14];
    unsigned int field14;           /* 0x14 */
};

extern void *__as__t10ApeTRefPtr1Z10AglSubMeshP10AglSubMesh(void *reference, struct AglSubMesh *value);
extern void *__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(void *reference, struct AglMaterial *value);

void AddMesh__11AglTopologyR10AglSubMeshP11AglMaterial(AglTopology *self, struct AglSubMesh *mesh,
                                                        struct AglMaterial *material)
{
    __as__t10ApeTRefPtr1Z10AglSubMeshP10AglSubMesh(&self->slots[self->slotCount].mesh, mesh);
    __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&self->slots[self->slotCount].material, material);
    self->slotCount = self->slotCount + 1;
    ((struct AglSubMeshTail *)mesh)->field14 = self->field13C;
}
