/* ShardGunShell_InitType__FP8MobyType -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the shard gun shell type: its ball physics dispatcher and
 * configuration, the dust material and the dust particle system.
 */

struct MobyType;

extern char g_shardgunShell_physics[];
extern char D_L03_002963A0[];
extern int D_L03_00350650;
extern int D_L03_002963F4;

extern void BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(void *t, unsigned short *value, int first, int other, int second, int extra);
extern void BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(void *config);
extern unsigned int DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(int layer, int texture, int zwrite, int colorKey, int alphaKey, int wrap, int bloom, int blend, int format, int prim);
extern int DUST_RegisterParticleSystem__FUi(unsigned int material);

void ShardGunShell_InitType__FP8MobyType(struct MobyType *type)
{
    BALLPHYSICS_DispatcherCreate__FP22BALLPHYSICS_DispatcherPUsiiii(g_shardgunShell_physics, (unsigned short *)(g_shardgunShell_physics + 0x2C), 8, 2, 4, 8);
    BALLPHYSICS_RefreshConfig__FP18BALLPHYSICS_Config(D_L03_002963A0);
    D_L03_002963F4 = DUST_RegisterParticleSystem__FUi(
        DRAW_SetMaterial__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode17DRAW_AlphaKeyMode16DRAW_TexWrapMode14DRAW_BloomMode14DRAW_BlendMode15DRAW_VertFormat13DRAW_PrimType(
            16, D_L03_00350650, 0, 0, 1, 0, 0, 1, 5, 0));
}
