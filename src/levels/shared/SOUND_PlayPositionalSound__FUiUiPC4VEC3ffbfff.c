/* SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Looks up a sound by bank and id; when the lookup succeeds, plays it as a
 * positional sound at the given position, otherwise returns the invalid handle.
 */

struct SOUND_ASSET_HANDLE {
    unsigned int word_00;   /* 0x00 */
    unsigned int word_04;   /* 0x04 */
};

extern int LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(unsigned int bank, unsigned int id, struct SOUND_ASSET_HANDLE *handle);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(struct SOUND_ASSET_HANDLE *handle, const void *pos, float a, float b, int c, float d, float e, float f);
extern int G_invalidSoundHandle;

int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const void *pos, float f0, float f1, int flag, float f2, float f3, float f4)
{
    struct SOUND_ASSET_HANDLE handle;

    handle.word_00 = 0;
    handle.word_04 = 0xFFFFFFFF;
    if (LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(bank, id, &handle) != 0) {
        return SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&handle, pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }
    return G_invalidSoundHandle;
}
