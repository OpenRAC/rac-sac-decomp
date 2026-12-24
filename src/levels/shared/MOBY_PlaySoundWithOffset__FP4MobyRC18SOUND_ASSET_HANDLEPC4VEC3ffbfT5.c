/* MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5 -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays a positional sound at the object and, when it started, attaches the object,
 * a flag and the offset to it and sets the callback that moves it with the object.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;
typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern void MOBY_GetMobyPos__FPC4MobyP4VEC3(const Moby *moby, VEC3 *pos);
extern unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *asset, const VEC3 *pos, float volume, float pitch, int a, float b, float c, float d);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_SetUserData__FUiPvUiUi(unsigned int handle, void *data, unsigned int first, unsigned int second);
extern void SOUND_SetUserCallback__FUiPFUi_v(unsigned int handle, void (*callback)(unsigned int));
extern void MOBY_UpdateSoundWithOffset__FUi(unsigned int handle);

unsigned int MOBY_PlaySoundWithOffset__FP4MobyRC18SOUND_ASSET_HANDLEPC4VEC3ffbfT5(Moby *moby, const SOUND_ASSET_HANDLE *asset, const VEC3 *offset, float volume, float pitch, int a, float b, int flag)
{
    VEC3 pos;
    unsigned int handle;

    MOBY_GetMobyPos__FPC4MobyP4VEC3(moby, &pos);
    handle = SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(asset, &pos, volume, pitch, a, b, 1.0f, 1.0f);
    if (!SOUND_IsHandleValid__FUi(handle)) {
        return handle;
    }
    SOUND_SetUserData__FUiPvUiUi(handle, moby, flag != 0, (unsigned int)offset);
    SOUND_SetUserCallback__FUiPFUi_v(handle, MOBY_UpdateSoundWithOffset__FUi);
    return handle;
}
