/* Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiR13AgxVertexDecl -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static factory: allocates a custom primitive-mesh record, copies the
 * eight-byte vertex declaration into it by value, then creates the mesh
 * from the material, primitive, two counts and the record's own copy of
 * the declaration. Returns the record.
 */

struct AglMaterial;

struct AgxVertexDecl {
    unsigned char pad_00[8];
};

struct AglPrimMeshCustomRec {
    void *mesh;                     /* 0x00 */
    struct AgxVertexDecl decl;      /* 0x04 */
};

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern void *CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl(
    struct AglMaterial *material, int prim, unsigned int a, unsigned int b, struct AgxVertexDecl *decl);

struct AglPrimMeshCustomRec *Create__17AglPrimMeshCustomP11AglMaterial12EAglMeshPrimUiUiR13AgxVertexDecl(
    struct AglMaterial *material, int prim, unsigned int a, unsigned int b, const struct AgxVertexDecl *src)
{
    struct AglPrimMeshCustomRec *rec;

    rec = _Alloc__6ApeMemUi10ApeMemPooli(0xC, 0, 0x10);
    rec->mesh = 0;
    rec->decl = *src;
    rec->mesh = CreateMesh__15AglPrimMeshBaseP11AglMaterial12EAglMeshPrimUiUiP13AgxVertexDecl(
        material, prim, a, b, &rec->decl);
    return rec;
}
