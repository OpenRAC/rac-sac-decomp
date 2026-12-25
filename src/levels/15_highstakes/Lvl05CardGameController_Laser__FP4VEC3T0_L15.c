/* Lvl05CardGameController_Laser__FP4VEC3T0 -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires a laser bolt from one point to the other and plays its sound at the start. The
 * handle that the sound call returns is not used.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct LASERBOLT_Troupe LASERBOLT_Troupe;

extern char D_L15_0039C2F0[];
extern SOUND_ASSET_HANDLE D_L15_0039B0C0;

extern void LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui(LASERBOLT_Troupe *troupe, const VEC3 *from, const VEC3 *to,
    unsigned int flags);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *pos,
    float volume, float pitch, int flag, float a, float b, float c);

void Lvl05CardGameController_Laser__FP4VEC3T0(VEC3 *from, VEC3 *to)
{
    LASERBOLT_Emit__FP16LASERBOLT_TroupePC4VEC3T1Ui((LASERBOLT_Troupe *)D_L15_0039C2F0, from, to, 0);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
        &D_L15_0039B0C0, from, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
