/* Ink_Init__Fv -- 372 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the four ink particle and decal systems once, storing each
 * returned handle in its slot, and refreshes the decal circle volume.
 */

extern int D_L01_0026D0D0[4];
extern char D_L01_0026D0E0[];
extern int D_L01_00325730;

extern int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int tex, int zwrite, int colorkey, int alphakey, int texwrap, int bloom, int blend, int vfmt, int prim);
extern int InkBlob_RegisterParticleSystem__FUi(int handle);
extern int InkFall_RegisterParticleSystem__FUi(int handle);
extern int InkDrip_RegisterParticleSystem__FUi(int handle);
extern int DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(int handle, void *ramp);
extern void DECAL_VolumeRefresh__FP18DECAL_CircleVolume(char *volume);

void Ink_Init__Fv(void)
{
    if (D_L01_0026D0D0[0] == -1) {
        D_L01_0026D0D0[0] = InkBlob_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, D_L01_00325730, 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L01_0026D0D0[1] == -1) {
        D_L01_0026D0D0[1] = DECAL_RampSystemRegister__FUiPFP9PAR_Group_v(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x10, D_L01_00325730, 0, 0, 1, 1, 0, 1, 6, 0), 0);
        DECAL_VolumeRefresh__FP18DECAL_CircleVolume(D_L01_0026D0E0);
    }
    if (D_L01_0026D0D0[2] == -1) {
        D_L01_0026D0D0[2] = InkFall_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x11, D_L01_00325730, 0, 0, 1, 1, 0, 1, 10, 0));
    }
    if (D_L01_0026D0D0[3] == -1) {
        D_L01_0026D0D0[3] = InkDrip_RegisterParticleSystem__FUi(
            DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(0x12, D_L01_00325730, 0, 0, 1, 1, 0, 1, 10, 0));
    }
}
