/* Create__11AglPrimMeshP11AglMaterial12EAglMeshPrimUiUi -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a primitive mesh for the given material (the default material
 * when none is given) with the shared vertex declaration, then stores the
 * mesh in a freshly allocated slot and returns that slot.
 */

typedef struct AglMaterial AglMaterial;

extern AglMaterial *GetDefaultMaterial__10AglPrimMgrb(int enable);
extern void *GetVertexDecl__10AglPrimMgrb(int enable);
extern void *CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl(AglMaterial *material, int prim, unsigned int a2, unsigned int a3, void *decl);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);

void *Create__11AglPrimMeshP11AglMaterial12EAglMeshPrimUiUi(AglMaterial *material, int prim, unsigned int a2, unsigned int a3)
{
    void *mesh;
    void *slot;

    if (!material) {
        material = GetDefaultMaterial__10AglPrimMgrb(0);
    }
    mesh = CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl(material, prim, a2, a3, GetVertexDecl__10AglPrimMgrb(0));
    slot = _Alloc__6ApeMemUi10ApeMemPooli(4, 0, 16);
    *(void **)slot = mesh;
    return slot;
}
