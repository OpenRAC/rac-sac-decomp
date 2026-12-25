/* CreateCaster__15AglShadowCaster -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the list of shadow volume meshes, one for each occupied sub-mesh
 * slot of the topology, from the last slot to the first.
 * The list ends with an empty mesh when the first slot is not occupied.
 */

typedef struct AglSubMesh AglSubMesh;

typedef struct AglTopologySlot {
    AglSubMesh *subMesh;        /* 0x00 */
    int unk_04;                 /* 0x04 */
} AglTopologySlot;

typedef struct AglTopology {
    char pad_00[0x10];
    AglTopologySlot slots[32];  /* 0x10 */
    unsigned short slotCount;   /* 0x110 */
} AglTopology;

typedef struct AglShadowVolumeMesh {
    void *mesh;                 /* 0x00 */
    short unk_04;               /* 0x04 */
    char unk_06;                /* 0x06 */
    struct AglShadowVolumeMesh *next; /* 0x08 */
} AglShadowVolumeMesh;

typedef struct AglShadowCaster {
    AglTopology *topology;      /* 0x00 */
    AglShadowVolumeMesh *list;  /* 0x04 */
    unsigned char isDisc;       /* 0x08 */
} AglShadowCaster;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern AglShadowVolumeMesh *__19AglShadowVolumeMesh(void *self);
extern void AddMesh__19AglShadowVolumeMeshP10AglSubMesh(AglShadowVolumeMesh *self, AglSubMesh *sub);

void CreateCaster__15AglShadowCaster(AglShadowCaster *self)
{
    AglShadowVolumeMesh *mesh;
    unsigned short i;

    self->isDisc = 0;
    i = self->topology->slotCount - 1;
    mesh = __19AglShadowVolumeMesh(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShadowVolumeMesh), 0, 16));
    self->list = mesh;
    mesh->next = 0;
    do {
        AglShadowVolumeMesh *last = mesh;
        AglTopologySlot *slot = &self->topology->slots[i];

        if (slot->subMesh != 0) {
            AddMesh__19AglShadowVolumeMeshP10AglSubMesh(mesh, slot->subMesh);
            mesh->unk_04 = 0;
            mesh = 0;
            if (i != 0) {
                mesh = __19AglShadowVolumeMesh(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(AglShadowVolumeMesh), 0, 16));
            }
            last->next = mesh;
        }
        i--;
    } while (i != 0xFFFF);
}
