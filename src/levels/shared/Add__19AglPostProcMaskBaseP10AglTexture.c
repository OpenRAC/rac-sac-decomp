/* Add__19AglPostProcMaskBaseP10AglTexture -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds a texture to the post-process mask material, creating the material
 * from its named hash on first use, and bumps the reference counts of the
 * texture slots the material already holds.
 */

struct AglPostProcMaskBase;
struct AglTexture;
struct AglMaterialBase;

struct ApeHashStr {
    unsigned int hash;  /* 0x00 */
};

struct AglRefCount {
    unsigned short count;   /* 0x00 */
};

struct AglMaterialBase {
    char pad_00[0x14];
    struct AglRefCount *refs[5];    /* 0x14 */
    unsigned char refCount;         /* 0x28 */
};

extern char D_FE_00128D08[];

extern struct AglMaterialBase **Add__19AglPostProcMaskBase(struct AglPostProcMaskBase *self);
extern unsigned int GenerateHash32__7ApeHashPCc(char *str);
extern struct AglMaterialBase *Create__14AglMaterialMgrRC10ApeHashStr(const struct ApeHashStr *hash);
extern void AddTexture__15AglMaterialBaseP10AglTexture(struct AglMaterialBase *self, struct AglTexture *texture);

struct AglMaterialBase **Add__19AglPostProcMaskBaseP10AglTexture(struct AglPostProcMaskBase *self,
                                                                 struct AglTexture *texture)
{
    struct AglMaterialBase **slot;
    struct ApeHashStr hash;
    struct AglMaterialBase *material;
    unsigned int i;

    slot = Add__19AglPostProcMaskBase(self);
    hash.hash = GenerateHash32__7ApeHashPCc(D_FE_00128D08);
    material = Create__14AglMaterialMgrRC10ApeHashStr(&hash);
    *slot = material;
    AddTexture__15AglMaterialBaseP10AglTexture(material, texture);
    i = 0;
    if ((*slot)->refCount != 0) {
        do {
            material = *slot;
            (*(material->refs + i++))->count++;
        } while (i < (*slot)->refCount);
    }
    return slot;
}
