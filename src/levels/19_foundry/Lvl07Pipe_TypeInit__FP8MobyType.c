/* Lvl07Pipe_TypeInit__FP8MobyType -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up the texture and the particle system of the smoke that shot pipes give off,
 * and looks up the sound of the leaking steam.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct MobyType;

extern unsigned int g_lvl07Pipe_shotSmoke_mat;
extern int D_L19_00333D14;                  /* smoke texture */
extern int D_L19_0027878C;                  /* smoke particle system */
extern SOUND_ASSET_HANDLE D_L19_003BF168;   /* steam sound */
extern const unsigned int D_L19_002BB7D0[];

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern int Smoke_RegisterParticleSystem__FUi(unsigned int material);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *handles,
                                                             unsigned int bank,
                                                             const unsigned int *names, int count);

void Lvl07Pipe_TypeInit__FP8MobyType(struct MobyType *type)
{
    g_lvl07Pipe_shotSmoke_mat = DRAW_SetMaterialTexHandle__FUii(g_lvl07Pipe_shotSmoke_mat,
                                                                D_L19_00333D14);
    D_L19_0027878C = Smoke_RegisterParticleSystem__FUi(g_lvl07Pipe_shotSmoke_mat);
    LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(&D_L19_003BF168, 0x6DBE0EA3, D_L19_002BB7D0, 1);
}
