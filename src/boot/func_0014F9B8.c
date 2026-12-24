/* func_0014F9B8 -- 1316 bytes.
 *
 * A function of the boot executable at 0x0014F9B8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Puts a sub-sound, or nothing, in one place of the sound's table. It
 * returns 37 for a bad index, 71 when the sub-sound already has a parent,
 * 72 when field_84 is set, and 73, 25 or 50 when the two sounds do not go
 * together. Both sounds are linked to each other, the old sub-sound is
 * detached, and the length, the list of lengths and the loop range follow
 * the change. Then the end of the stream channel is updated, or the loop
 * range and position of each channel that plays the sound. Returns 0.
 * The original code tests field_84 a second time after the early return.
 * It also tests the codec for null when it passes the address of its part
 * at offset 0x1C, although a codec was already read through.
 */

typedef struct Sound Sound;

typedef struct {
    short offset;           /* 0x00 */
    short index;            /* 0x02 */
    int (*fn)();            /* 0x04 */
} Method;

typedef struct {
    char pad_000[0x110];
    unsigned int length;    /* 0x110 */
    char pad_114[0x1C];
} WaveFormat;               /* 0x130 */

typedef struct {
    int field_00;
} CodecState;

typedef struct {
    char pad_00[0x1C];
    CodecState state;       /* 0x1C */
    char pad_20[0x54];
    int (*getWaveFormat)(CodecState *state, int index, WaveFormat *format); /* 0x74 */
    char pad_78[0x50];
    int flags;              /* 0xC8 */
} Codec;

typedef struct {
    char pad_000[0x1C0];
} Channel;

typedef struct {
    char pad_000[0x154];
    int channelCount;       /* 0x154 */
    Channel *channels;      /* 0x158 */
    char pad_15C[0xCD4];
    void *lock_E30;         /* 0xE30 */
} System;

typedef struct {
    char pad_00[0x4C];
    const Method *table;    /* 0x4C */
} Stream;

typedef struct {
    int index;              /* 0x00 */
    unsigned int length;    /* 0x04 */
} Entry;

typedef struct {
    char pad_00[0x3C];
    Codec *codec;           /* 0x3C */
    char pad_40[0x60];
    int field_A0;           /* 0xA0 */
} Sample;

struct Sound {
    char pad_000[0x14];
    int format;             /* 0x014 */
    int mode;               /* 0x018 */
    char pad_01C[0x08];
    unsigned int length;    /* 0x024 */
    int field_28;
    unsigned int loopStart; /* 0x02C */
    unsigned int loopLength; /* 0x030 */
    int field_34;
    int flags;              /* 0x038 */
    Codec *codec;           /* 0x03C */
    int channels;           /* 0x040 */
    char pad_044[0x3C];
    Sound **subSounds;      /* 0x080 */
    Sound *field_84;        /* 0x084 */
    int subSoundCount;      /* 0x088 */
    int subSoundsUsed;      /* 0x08C */
    Sound *parent;          /* 0x090 */
    int subSoundIndex;      /* 0x094 */
    Entry *entries;         /* 0x098 */
    int entryCount;         /* 0x09C */
    int field_A0;           /* 0x0A0 */
    int sampleCount;        /* 0x0A4 */
    Sample *samples[19];    /* 0x0A8 */
    System *system;         /* 0x0F4 */
    char pad_0F8[0x38];
    const Method *table;    /* 0x130 */
    char pad_134[0x10];
    Stream *stream;         /* 0x144 */
};

extern int func_00142690(Channel *channel, unsigned int position, int unit);
extern int func_00143250(Channel *channel, unsigned int start, int startUnit,
    unsigned int end, int endUnit);
extern int func_00145068(Channel *channel, Sound **sound);
extern int func_00145190(Channel *channel, unsigned int *position, int unit);
extern int func_0014A258(void *section);
extern int func_0014A2C0(void *section);

static __inline__ int Sound_IsStream(Sound *sound)
{
    return sound->table[3].fn((char *)sound + sound->table[3].offset);
}

int func_0014F9B8(Sound *self, int index, Sound *subSound)
{
    unsigned int oldLength = 0;
    unsigned int newLength = 0;
    Sound *old;
    int locked;
    int i;

    if (index < 0 || index >= self->subSoundCount) return 37;
    if (subSound && subSound->parent) return 71;
    if (self->field_84) return 72;

    if (subSound && self->entries) {
        if (Sound_IsStream(subSound) != Sound_IsStream(self)) return 73;
        if ((subSound->mode & 0x200) != (self->mode & 0x200)) return 73;
        if (subSound->format != self->format) return 25;
        if (subSound->channels != self->channels) return 25;
        if (!(subSound->mode & 0x40) && !Sound_IsStream(subSound)) return 50;
    }

    locked = 0;
    if (Sound_IsStream(self)) {
        Sound *current = self;

        if (self->field_84) {
            current = self->field_84;
        } else if (self->subSounds) {
            current = self->subSounds[self->subSoundIndex];
        }
        if (current && (current->flags & 0xC) == 4) locked = 1;
    }
    if (locked) func_0014A258(self->system->lock_E30);

    old = self->subSounds[index];
    if (old) {
        if (old->field_84) {
            WaveFormat format;

            self->codec->getWaveFormat(self->codec ? &self->codec->state : 0, index, &format);
            oldLength = format.length;
        } else {
            oldLength = old->length;
        }
    }

    if (subSound) {
        if (!Sound_IsStream(subSound)) {
            int j;

            for (j = 0; j < subSound->sampleCount; j++) {
                subSound->samples[j]->codec = self->codec;
                if (old) subSound->samples[j]->field_A0 = old->field_A0;
            }
        }
        subSound->subSoundIndex = index;
        subSound->parent = self;
        if (subSound->field_84) {
            WaveFormat format;

            subSound->codec->getWaveFormat(self->codec ? &self->codec->state : 0, index, &format);
            newLength = format.length;
        } else {
            newLength = subSound->length;
        }
    }

    if (old) {
        if (!Sound_IsStream(self)) {
            if (old->parent->codec == old->codec) old->codec = 0;
        }
        old->parent = 0;
        if (!subSound) self->subSoundsUsed--;
    } else if (subSound) {
        self->subSoundsUsed++;
    }

    self->subSounds[index] = subSound;

    if (self->entryCount) {
        if (!self->codec || !(self->codec->flags & 0x10)) {
            self->length = self->length - oldLength + newLength;
        }
        for (i = 0; i < self->entryCount; i++) {
            if (self->entries[i].index == index) self->entries[i].length = newLength;
        }
    }

    self->loopStart = 0;
    self->loopLength = self->length;

    if (Sound_IsStream(self)) {
        self->stream->table[24].fn((char *)self->stream + self->stream->table[24].offset,
            0, self->length - 1);
    } else if ((self->mode & 0x40) && self->format > 0 && self->format < 6) {
        for (i = 0; i < self->system->channelCount; i++) {
            Sound *playing = 0;

            func_00145068(&self->system->channels[i], &playing);
            if (playing == self) {
                unsigned int position;
                unsigned int playingIndex;

                func_00143250(&self->system->channels[i], self->loopStart, 2,
                    self->loopLength - 1, 2);
                func_00145190(&self->system->channels[i], &position, 2);
                func_00145190(&self->system->channels[i], &playingIndex, 0x100000);
                if (index < playingIndex) {
                    position = position - oldLength + newLength;
                    func_00142690(&self->system->channels[i], position, 2);
                }
            }
        }
    }

    if (Sound_IsStream(self)) {
        if (subSound) self->flags |= 0x10;
        if (locked) func_0014A2C0(self->system->lock_E30);
    }
    return 0;
}
