/* Assign the submesh's retained default material. */

struct AglMaterial;

struct AglSubMeshBase {
    unsigned char prefix[0x10];
    struct AglMaterial *material;
};

extern struct AglMaterial **__as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(
    struct AglMaterial **reference, struct AglMaterial *material);

struct AglMaterial **SetDefMaterial__14AglSubMeshBaseR11AglMaterial(struct AglSubMeshBase *mesh, struct AglMaterial *material)
{
    return __as__t10ApeTRefPtr1Z11AglMaterialP11AglMaterial(&mesh->material, material);
}
