/* EnemyVehicleTorpedo_TypeInit__FP8MobyType -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the particles, material and boat effects the torpedoes use.
 */

extern int D_L17_002A7694;
extern int D_L17_001FA418;
extern char D_L17_001FA460[];
extern char D_L17_001FA488[];

extern void BoatSpray_RefreshConfig__FP15BoatSprayConfig(void *config);
extern void FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(int id);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int GENPAR_TorpedoAirRegister__FUi(unsigned int material);
extern void GENPAR_TorpedoAirRefreshConfig__FP23GENPAR_TorpedoAirConfigUi(void *config, unsigned int material);
extern void BoatEffects_Init__Fv(void);

void EnemyVehicleTorpedo_TypeInit__FP8MobyType(void *type)
{
    unsigned int material;

    BoatSpray_RefreshConfig__FP15BoatSprayConfig(D_L17_001FA460);
    FIRECRACKER_Register__F27FIRECRACKER_SortedBuiltinID(4);
    material = DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
        0x10, D_L17_002A7694, 0, 0, 1, 1, 0, 1, 10, 2);
    D_L17_001FA418 = GENPAR_TorpedoAirRegister__FUi(material);
    GENPAR_TorpedoAirRefreshConfig__FP23GENPAR_TorpedoAirConfigUi(D_L17_001FA488, material);
    BoatEffects_Init__Fv();
}
