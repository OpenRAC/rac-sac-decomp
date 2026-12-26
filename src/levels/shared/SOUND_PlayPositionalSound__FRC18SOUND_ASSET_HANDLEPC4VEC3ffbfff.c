/* SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff -- 932 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a sound at a point. A looping sound that already plays as often as it may is refused. The
 * channel is the next free one after the first five; pitch, with a random part, and volume come from
 * the sound entry and the two factors. Returns the channel number plus one, or the invalid handle. The
 * retail code also asks FMOD for the number of the channel and does not use the answer.
 */

typedef struct FMOD_System FMOD_System;
typedef struct FMOD_Sound FMOD_Sound;
typedef struct FMOD_Channel FMOD_Channel;
typedef struct ChannelGroup ChannelGroup;
typedef struct ApeRandom ApeRandom;

typedef struct {
    unsigned int flags;             /* 0x00; bit 0 = looping */
    FMOD_Sound *sound;              /* 0x04 */
} SoundDef;

typedef struct {
    char pad_00[5];
    unsigned char volume;           /* 0x05; of 127 */
    unsigned short pitch;           /* 0x06; of 4096 */
    unsigned char minDistance;      /* 0x08 */
    unsigned short pitchRange;      /* 0x0A; of 4096 */
    unsigned short def;             /* 0x0C */
    unsigned short maxInstances;    /* 0x0E */
} SoundEntry;

typedef struct {
    char pad_00[0x14];
    const char *name;               /* 0x14 */
    char pad_18[8];
    SoundEntry *entries;            /* 0x20 */
    char pad_24[4];
    SoundDef *defs;                 /* 0x28 */
} SoundBank;

typedef struct {
    SoundBank *bank;                /* 0x00 */
    unsigned int index;             /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct SoundSlot {
    SoundEntry *entry;              /* 0x00 */
    SoundDef *def;                  /* 0x04 */
    FMOD_Channel *channel;          /* 0x08 */
    void (*callback)(unsigned int); /* 0x0C */
    void *userPointer;              /* 0x10 */
    unsigned int userData0;         /* 0x14 */
    unsigned int userData1;         /* 0x18 */
} SoundSlot;

extern SoundSlot D_FE_00141548[];

/* slots in use */
extern unsigned int D_FE_00141530[2];

/* slots still to be stopped */
extern unsigned int D_FE_00141538[2];

/* next channel to try */
extern int D_FE_000F4EC4;

/* everything is paused */
extern unsigned char D_FE_000F4E1D;

extern ChannelGroup *D_FE_00141C48;

extern ApeRandom g_apeRandom;
extern unsigned int G_invalidSoundHandle;
extern const char D_FE_00117750[];
extern FMOD_System *SOUND_GetSystem__Fv(void);
extern int isPlaying__Q24FMOD7ChannelPb(FMOD_Channel *self, unsigned char *playing);

extern int playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(FMOD_System *self, int index,
    FMOD_Sound *sound, int paused, FMOD_Channel **channel);

extern int getIndex__Q24FMOD7ChannelPi(FMOD_Channel *self, int *index);
extern int getDefaults__Q24FMOD5SoundPfN21Pi(FMOD_Sound *self, float *frequency, float *volume, float *pan, int *priority);
extern float GetFloat32__9ApeRandomff(ApeRandom *self, float min, float max);
extern int setVolume__Q24FMOD7Channelf(FMOD_Channel *self, float volume);
extern int setFrequency__Q24FMOD7Channelf(FMOD_Channel *self, float frequency);
extern int set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(FMOD_Channel *self, const void *position, const void *velocity);
extern int set3DMinMaxDistance__Q24FMOD7Channelff(FMOD_Channel *self, float min, float max);
extern int setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(FMOD_Channel *self, ChannelGroup *group);
extern int setPaused__Q24FMOD7Channelb(FMOD_Channel *self, int paused);
extern void Warn__6ApeLogPCce(const char *format, ...);

static __inline__ unsigned char IsOneShot(const SoundDef *def)
{
    return ((unsigned char)def->flags ^ 1) & 1;
}

static __inline__ int IsBitSet(unsigned int *bits, int index)
{
    return bits[index >> 5] & (1 << (index & 31));
}

static __inline__ void SetBit(unsigned int *bits, int index)
{
    bits[index >> 5] |= 1 << (index & 31);
}

unsigned int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *handle,
    const void *position, float volumeScale, float pitchScale, int unused, float f2, float f3, float f4)
{
    if (handle->bank != 0) {
        SoundEntry *entry = &handle->bank->entries[handle->index];
        SoundDef *def = &handle->bank->defs[entry->def];
        FMOD_System *system = SOUND_GetSystem__Fv();
        SoundSlot *slot;
        int index;

        if (entry->maxInstances != 0 && (def->flags & 1)) {
            unsigned int count = 0;
            unsigned int i;

            for (i = 5; i < 64; i++) {
                unsigned char playing;

                if (D_FE_00141548[i].entry == entry && isPlaying__Q24FMOD7ChannelPb(D_FE_00141548[i].channel, &playing) == 0 && playing) {
                    count++;
                    if (count >= entry->maxInstances) {
                        return G_invalidSoundHandle;
                    }
                }
            }
        }
        slot = 0;
        index = D_FE_000F4EC4;
        while (index != 0) {
            if (!IsBitSet(D_FE_00141530, index)) {
                D_FE_000F4EC4 = index < 63 ? index + 1 : 5;
                slot = &D_FE_00141548[index];
                break;
            }
            index++;
            if (index >= 64) {
                index = 5;
            }
            if (index == D_FE_000F4EC4) {
                break;
            }
        }
        if (slot != 0) {
            slot->callback = 0;
            slot->userPointer = 0;
            slot->userData0 = 0;
            slot->userData1 = 0;
            if (playSound__Q24FMOD6System17FMOD_CHANNELINDEXPQ24FMOD5SoundbPPQ24FMOD7Channel(system, index, def->sound, 1,
                    &slot->channel) == 0) {
                int channelIndex;
                float frequency;
                float volume;
                float pan;
                int priority;
                float pitch;

                slot->entry = entry;
                slot->def = def;
                getIndex__Q24FMOD7ChannelPi(slot->channel, &channelIndex);
                getDefaults__Q24FMOD5SoundPfN21Pi(def->sound, &frequency, &volume, &pan, &priority);
                pitch = entry->pitchRange * (1.0f / 4096.0f);
                pitch = GetFloat32__9ApeRandomff(&g_apeRandom, -pitch, pitch) + entry->pitch * (1.0f / 4096.0f);
                frequency = frequency * pitch * pitchScale;
                volume = volume * (entry->volume * (1.0f / 127.0f)) * volumeScale;
                setVolume__Q24FMOD7Channelf(slot->channel, volume);
                setFrequency__Q24FMOD7Channelf(slot->channel, frequency);
                set3DAttributes__Q24FMOD7ChannelPC11FMOD_VECTORT1(slot->channel, position, 0);
                set3DMinMaxDistance__Q24FMOD7Channelff(slot->channel, entry->minDistance, 10000.0f);
                setChannelGroup__Q24FMOD7ChannelPQ24FMOD12ChannelGroup(slot->channel, D_FE_00141C48);
                if (!D_FE_000F4E1D || IsOneShot(def)) {
                    setPaused__Q24FMOD7Channelb(slot->channel, 0);
                }
                SetBit(D_FE_00141530, index);
                return index + 1;
            }
            SetBit(D_FE_00141538, index);
        } else {
            Warn__6ApeLogPCce(D_FE_00117750, handle->bank->name, handle->index);
        }
    }
    return G_invalidSoundHandle;
}
