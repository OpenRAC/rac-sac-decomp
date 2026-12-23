/* Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3 -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the wrong-answer sound of the quiz at the given position.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

extern SOUND_ASSET_HANDLE D_L15_0039B0D8;
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);

void Lvl05CardGameController_PlayQuizIncorrect__FPC4VEC3(const VEC3 *pos)
{
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&D_L15_0039B0D8, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
