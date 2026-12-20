/* AddMesh__19AglShadowVolumeMeshP10AglSubMesh -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Allocates a shadow mesh object from the general pool, constructs it,
 * stores it in the volume and adds the given sub-mesh to it.
 */
typedef struct AglSubMesh AglSubMesh;

typedef struct AglShadowVolumeMesh {
    void *mesh;             /* 0x00 */
} AglShadowVolumeMesh;

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void __17AglShadowMeshBase(void *self);
extern void AddMesh__17AglShadowMeshBaseP10AglSubMesh(void *self, AglSubMesh *sub);

void AddMesh__19AglShadowVolumeMeshP10AglSubMesh(AglShadowVolumeMesh *self, AglSubMesh *sub)
{
    void *mesh;

    mesh = _Alloc__6ApeMemUi10ApeMemPooli(0x8024, 0, 16);
    __17AglShadowMeshBase(mesh);
    self->mesh = mesh;
    AddMesh__17AglShadowMeshBaseP10AglSubMesh(mesh, sub);
}
