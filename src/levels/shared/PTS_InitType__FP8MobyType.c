/* PTS_InitType__FP8MobyType -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the explosion and bullet trail systems and looks up the two sounds,
 * which come from another bank on two of the levels.
 */

typedef struct MobyType MobyType;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

extern int G_levelId;
extern int D_L14_00350158;
extern int D_L14_003DD4A0;
extern SOUND_ASSET_HANDLE D_L14_003DA570[2];
extern const unsigned int D_L14_002D7B40[2];
extern const unsigned int D_L14_002D7B48[2];

extern void Explosion_RegisterSystems__Fv(void);
extern int RegisterBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
    int layer, int texture, int zwrite, int colorKey, int bloom, int blend);
extern void LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(SOUND_ASSET_HANDLE *h, unsigned int id,
                                                             const unsigned int *list, int count);

void PTS_InitType__FP8MobyType(MobyType *type)
{
    Explosion_RegisterSystems__Fv();
    D_L14_003DD4A0 =
        RegisterBulletTrailSystem__F10DRAW_Layeri15DRAW_ZWriteMode17DRAW_ColorKeyMode14DRAW_BloomMode14DRAW_BlendMode(
            16, D_L14_00350158, 0, 0, 0, 3);
    if (G_levelId == 14 || G_levelId == 25) {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L14_003DA570, 0xEC4D79D0, D_L14_002D7B48, 2);
    } else {
        LOADER_FindSounds__FP18SOUND_ASSET_HANDLEUiPCUii(D_L14_003DA570, 0xC62424EA, D_L14_002D7B40, 2);
    }
}
