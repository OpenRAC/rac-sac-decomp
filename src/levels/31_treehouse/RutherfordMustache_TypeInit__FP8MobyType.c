/* RutherfordMustache_TypeInit__FP8MobyType -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares the mustache overlay material and records the corners of its
 * texture, packed as two 16-bit texel coordinates each.
 */

typedef struct MobyType MobyType;

extern unsigned int D_L31_003888C8;
extern int D_L31_002FDACC;
extern unsigned int D_L31_00249304;
extern int D_L31_00249308;
extern int D_L31_0024930C;

extern unsigned int DRAW_SetMaterialLayer__FUi10DRAW_Layer(unsigned int material, int layer);
extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void DRAW_GetTextureSize__FPiT0i(int *width, int *height, int texture);

void RutherfordMustache_TypeInit__FP8MobyType(MobyType *type)
{
    int width;
    int height;

    D_L31_00249304 = DRAW_SetMaterialLayer__FUi10DRAW_Layer(D_L31_003888C8, 30);
    D_L31_00249304 = DRAW_SetMaterialTexHandle__FUii(D_L31_00249304, D_L31_002FDACC);
    DRAW_GetTextureSize__FPiT0i(&width, &height, D_L31_00249304 >> 20);
    D_L31_00249308 = 0;
    D_L31_0024930C = width | (height << 16);
}
