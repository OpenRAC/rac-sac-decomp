/* func_FE_011548 -- 700 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates one streamed sound: starts it on a channel once its file is open, then
 * keeps its play time and moves its volume along the running fade, which stops the
 * stream when it ends in silence.
 */

typedef struct FMOD_System FMOD_System;
typedef struct FMOD_Sound FMOD_Sound;
typedef struct FMOD_Channel FMOD_Channel;
typedef struct ChannelGroup ChannelGroup;

typedef struct SoundStreamInstance {
    FMOD_Sound *sound;                      /* 0x00 */
    FMOD_Channel *channel;                  /* 0x04 */
    float playTime;                         /* 0x08 */
    float volume;                           /* 0x0C */
    float fadeTime;                         /* 0x10 */
    float fadeTarget;                       /* 0x14 */
    float fadeRate;                         /* 0x18 */
    int flags;                              /* 0x1C, stream type in the low three bits */
    unsigned int position;                  /* 0x20 */
} SoundStreamInstance;

typedef struct StreamChannel {
    FMOD_Channel *channel;                  /* 0x00 */
    char pad_04[0x18];
} StreamChannel;

typedef struct ApeTime {
    int frame;                              /* 0x00 */
    float deltaTime;                        /* 0x04 */
} ApeTime;

extern StreamChannel D_FE_00141550[];
extern ChannelGroup *D_FE_00141C4C;
extern ChannelGroup *D_FE_00141C50;
extern ChannelGroup *D_FE_00141C54;
extern unsigned char D_FE_000F4E1D;

extern FMOD_System *SOUND_GetSystem__Fv(void);
extern ApeTime *Inst__3Ape(void);
extern int getOpenState__Q24FMOD5SoundP14FMOD_OPENSTATEPUiPb(FMOD_Sound *self, int *state, unsigned int *percent,
    unsigned char *starving);
extern int playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(FMOD_System *self, int index,
    FMOD_Sound *sound, int paused, FMOD_Channel **channel);
extern int setVolume__Q24FMOD7Channelf(FMOD_Channel *self, float volume);
extern int getVolume__Q24FMOD7ChannelPf(FMOD_Channel *self, float *volume);
extern int setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(FMOD_Channel *self, ChannelGroup *group);
extern int setPaused__Q24FMOD7Channelb(FMOD_Channel *self, int paused);
extern int getPaused__Q24FMOD7ChannelPb(FMOD_Channel *self, unsigned char *paused);
extern int getPosition__Q24FMOD7ChannelPUiUi(FMOD_Channel *self, unsigned int *position, unsigned int unit);
extern int getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(FMOD_Channel *self, FMOD_Sound **sound);
extern int SNDSTREAM_StopInstance__FP19SoundStreamInstance(SoundStreamInstance *instance);

void func_FE_011548(SoundStreamInstance *self)
{
    unsigned char paused;
    int state;
    unsigned int position;
    FMOD_Sound *current;
    float volume;

    if (self->sound != 0) {
        if (self->channel == 0) {
            if (getOpenState__Q24FMOD5SoundP14FMOD_OPENSTATEPUiPb(self->sound, &state, 0, 0) == 0) {
                if (state == 0) {
                    if (playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(SOUND_GetSystem__Fv(),
                            self->flags & 7, self->sound, 1, &D_FE_00141550[self->flags & 7].channel) == 0) {
                        int type = self->flags & 7;
                        float startVolume = self->volume;
                        ChannelGroup *group;

                        self->channel = D_FE_00141550[type].channel;
                        if (type != 2) {
                            if (type == 1) {
                                group = D_FE_00141C50;
                            } else {
                                group = D_FE_00141C4C;
                            }
                        } else {
                            group = D_FE_00141C54;
                        }
                        setVolume__Q24FMOD7Channelf(self->channel, startVolume);
                        setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(self->channel, group);
                        setPaused__Q24FMOD7Channelb(self->channel, D_FE_000F4E1D);
                    } else {
                        self->sound = 0;
                        self->flags |= 8;
                    }
                    self->flags &= ~0x10;
                }
            } else {
                self->sound = 0;
                self->flags |= 8;
                self->flags &= ~0x10;
            }
        } else {
            float elapsed = 0.0f;

            if (getPosition__Q24FMOD7ChannelPUiUi(self->channel, &position, 1) == 0
                && getCurrentSound__Q24FMOD7ChannelPPQ24FMOD5Sound(self->channel, &current) == 0) {
                if (position > self->position) {
                    elapsed = (position - self->position) * 0.001f;
                }
                paused = 0;
                if (getPaused__Q24FMOD7ChannelPb(self->channel, &paused) == 0 && !paused) {
                    self->playTime += Inst__3Ape()->deltaTime;
                }
                self->position = position;
            }
            if (self->fadeTime > 0.0f && elapsed > 0.0f) {
                float newVolume = self->fadeTarget;
                int stop = 0;

                if (elapsed < self->fadeTime) {
                    getVolume__Q24FMOD7ChannelPf(self->channel, &volume);
                    self->fadeTime -= elapsed;
                    newVolume = volume + self->fadeRate * elapsed;
                } else {
                    self->fadeTime = 0.0f;
                    if (newVolume <= 0.0f) {
                        stop = 1;
                    }
                }
                self->volume = newVolume;
                setVolume__Q24FMOD7Channelf(self->channel, newVolume);
                if (stop) {
                    SNDSTREAM_StopInstance__FP19SoundStreamInstance(self);
                }
            }
        }
    }
}
