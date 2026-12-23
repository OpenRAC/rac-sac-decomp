/* DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Packs the drawing options and the texture index of a material into one word.
 */

typedef struct DRAW_Material {
    unsigned int layer : 5;
    unsigned int zWrite : 1;
    unsigned int colorKey : 1;
    unsigned int alphaKey : 1;
    unsigned int texWrap : 1;
    unsigned int bloom : 1;
    unsigned int blend : 4;
    unsigned int vertFormat : 4;
    unsigned int primType : 2;
    unsigned int texture : 12;
} DRAW_Material;

unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zWrite, int colorKey, int alphaKey, int texWrap, int bloom, int blend, int vertFormat, int primType)
{
    DRAW_Material material;
    material.layer = layer;
    material.texture = texture;
    material.zWrite = zWrite;
    material.colorKey = colorKey;
    material.alphaKey = alphaKey;
    material.texWrap = texWrap;
    material.bloom = bloom;
    material.blend = blend;
    material.vertFormat = vertFormat;
    material.primType = primType;
    return *(unsigned int *)&material;
}
