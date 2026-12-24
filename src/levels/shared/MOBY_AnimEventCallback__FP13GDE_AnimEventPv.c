/* MOBY_AnimEventCallback__FP13GDE_AnimEventPv -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Plays the sound of an animation event on the moby; a looping sound is started once and
 * marked in the moby's flags.
 */

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;       /* 0x00 */
    unsigned int word_04;       /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int type;          /* 0x24 */
    char pad_28[4];
    unsigned int bank;          /* 0x2C */
    char pad_30[4];
    unsigned int sound;         /* 0x34 */
} GDE_AnimEvent;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
} Moby;

extern int LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(unsigned int bank, unsigned int id, SOUND_ASSET_HANDLE *handle);
extern int SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(SOUND_ASSET_HANDLE *handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *self, const SOUND_ASSET_HANDLE *handle, float volume, float pitch, int positional, float distance, unsigned char channel, int event);

/* The handle has a copy constructor, so it is passed as the address of a copy. */
static __inline__ int IsLooping(const SOUND_ASSET_HANDLE *handle)
{
    SOUND_ASSET_HANDLE copy = *handle;

    return SOUND_IsLooping__FG18SOUND_ASSET_HANDLE(&copy);
}

void MOBY_AnimEventCallback__FP13GDE_AnimEventPv(GDE_AnimEvent *event, void *data)
{
    Moby *moby = data;
    SOUND_ASSET_HANDLE handle;

    handle.word_00 = 0;
    handle.word_04 = 0xFFFFFFFF;
    if (event->type == 0x0FDA0134) {
        if (LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(event->bank, event->sound, &handle)) {
            if (IsLooping(&handle)) {
                if (!(moby->flags & 0x100000)) {
                    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &handle, 1.0f, 1.0f, 1, 1.0f, 0, 1);
                    moby->flags |= 0x100000;
                }
            } else {
                MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &handle, 1.0f, 1.0f, 1, 1.0f, 0, 1);
            }
        }
    }
}
