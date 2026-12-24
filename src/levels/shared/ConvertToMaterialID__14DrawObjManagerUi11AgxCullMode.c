/* ConvertToMaterialID__14DrawObjManagerUi11AgxCullMode -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs a texture handle and a cull mode into a material id word, with a
 * flag bit that is set when the texture handle is valid. The word is cleared
 * first and each field is masked out again before it is set, as the retail code
 * does.
 */

extern int IsTextureHandleValid__14DrawObjManagerUi(void *self, unsigned int h);
extern void *memset(void *dst, int c, unsigned int n);

int ConvertToMaterialID__14DrawObjManagerUi11AgxCullMode(void *self, unsigned int handle, int cull)
{
    int mat;
    unsigned int tex;
    unsigned int flag;

    memset(&mat, 0, 4);
    tex = handle >> 9;
    flag = handle >> 5;
    mat = (mat & ~0x1E) | (tex & 0x1E);
    mat = (mat & ~0x1) | (flag & 0x1);
    mat = (mat & ~0x1E0) | ((cull & 0xF) << 5);
    if (IsTextureHandleValid__14DrawObjManagerUi(self, handle)) {
        mat |= 0x200;
    } else {
        mat &= ~0x200;
    }
    return mat;
}
