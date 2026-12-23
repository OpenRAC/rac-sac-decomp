/* SoundFileSeekCB__FPvUiT0 -- 476 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Seek callback of the sound file system, followed by the callback that starts
 * a streamed sound on its channel once it has finished opening.
 */

typedef struct {
    char pad_00[0x28];
    short seekOffset;   /* 0x28 */
    short pad_2A;
    int (*seek)(void *self, unsigned long long position, int origin); /* 0x2C */
} FileVTable;

typedef struct {
    char pad_00[0x110];
    FileVTable *vtable; /* 0x110 */
} File;

typedef struct {
    void *sound;        /* 0x00 */
    void *channel;      /* 0x04 */
    int unk_08;
    float volume;       /* 0x0C */
    char pad_10[0xC];
    int flags;          /* 0x1C */
} StreamedSound;

typedef struct {
    void *channel;      /* 0x00 */
    char pad_04[0x18];
} StreamChannel;

extern int FMOD_Sound_GetUserData(void *sound, void *userData);
extern int getOpenState__Q24FMOD5SoundP14FMOD_OPENSTATEPUiPb(void *sound, int *state, unsigned int *percent, unsigned char *starving);
extern void *SOUND_GetSystem__Fv(void);
extern int playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(void *system, int index, void *sound, int paused, void **channel);
extern int setVolume__Q24FMOD7Channelf(void *channel, float volume);
extern int setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(void *channel, void *group);
extern int setPaused__Q24FMOD7Channelb(void *channel, int paused);
extern StreamChannel D_FE_00141550[];
extern void *D_FE_00141C4C;
extern void *D_FE_00141C50;
extern void *D_FE_00141C54;
extern unsigned char D_FE_000F4E1D;

int SoundFileSeekCB__FPvUiT0(void *handle, unsigned int position, void *userData)
{
    File *file = handle;
    int result = 0;

    if (file != 0) {
        file->vtable->seek((char *)file + file->vtable->seekOffset, position, 0);
    } else {
        result = 0x25;
    }
    return result;
}

int func_FE_0134A8(void *sound, int result)
{
    StreamedSound *stream = 0;

    FMOD_Sound_GetUserData(sound, &stream);
    if (result == 0) {
        int state;

        if (getOpenState__Q24FMOD5SoundP14FMOD_OPENSTATEPUiPb(stream->sound, &state, 0, 0) == 0 && state == 0) {
            if (playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(SOUND_GetSystem__Fv(), stream->flags & 7,
                    stream->sound, 1, &D_FE_00141550[stream->flags & 7].channel) == 0) {
                void *group;
                float volume;

                stream->channel = D_FE_00141550[stream->flags & 7].channel;
                volume = stream->volume;
                if ((stream->flags & 7) != 2) {
                    if ((stream->flags & 7) == 1) {
                        group = D_FE_00141C50;
                    } else {
                        group = D_FE_00141C4C;
                    }
                } else {
                    group = D_FE_00141C54;
                }
                setVolume__Q24FMOD7Channelf(stream->channel, volume);
                setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(stream->channel, group);
                setPaused__Q24FMOD7Channelb(stream->channel, D_FE_000F4E1D);
            } else {
                stream->flags |= 8;
            }
        }
        stream->flags &= ~0x10;
    } else if (stream != 0) {
        stream->flags |= 8;
        stream->flags &= ~0x10;
    }
    return 0;
}
