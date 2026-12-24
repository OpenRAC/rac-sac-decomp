/* Spitfire_InitType__FP8MobyType -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the material and the particle system of the spin whip, and registers
 * the two firecracker effects the spitfire uses.
 */

struct MobyType;

extern int D_L01_00325564;
extern int D_L01_0026CA80;
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
    int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int Spitfire_RegisterSpinWhipSystem__FUi(unsigned int material);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);

static __inline__ void RegisterSpinWhip(int *system, unsigned int material)
{
    *system = Spitfire_RegisterSpinWhipSystem__FUi(material);
}

void Spitfire_InitType__FP8MobyType(struct MobyType *type)
{
    RegisterSpinWhip(&D_L01_0026CA80,
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L01_00325564, 0, 1, 1, 1, 0, 3, 6, 0));
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(7);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(3);
}
