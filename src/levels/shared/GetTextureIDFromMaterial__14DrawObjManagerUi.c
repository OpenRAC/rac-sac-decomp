/* GetTextureIDFromMaterial__14DrawObjManagerUi -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Takes the top 12 bits of a material word. Four reserved top-bit patterns
 * and a zero value give no texture. Any other value is shifted down by 20
 * bits and looked up as a texture handle.
 */

struct AglTexture;

extern struct AglTexture *GetTextureID__14DrawObjManagerUi(unsigned int handle);

struct AglTexture *GetTextureIDFromMaterial__14DrawObjManagerUi(unsigned int material)
{
    unsigned int top;

    top = material & 0xFFF00000;
    if (top != 0 && top != 0xFFE00000 && top != 0xFFD00000 && top != 0xFFC00000 && top != 0xFFB00000)
        return GetTextureID__14DrawObjManagerUi(material >> 20);
    return 0;
}
