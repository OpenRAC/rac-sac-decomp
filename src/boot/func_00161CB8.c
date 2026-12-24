/* func_00161CB8 -- 1004 bytes.
 *
 * A function of the boot executable at 0x00161CB8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Sets the position of a channel in its sound. A position in unit 1 is divided
 * by 1000 and multiplied by the rate, and one in unit 4 goes through
 * func_001522D0; both become unit 2. Unit 0x80000 selects an entry of the
 * sound's list and becomes position 0 in unit 1. In unit 2, when the selected
 * part is already current and the flags allow it, only the sound at 0x84 is
 * moved to that part. Otherwise, when the thread is the one kept in the system,
 * a sound with mode bit 0x10000 gets state 7 and the request is stored; if
 * virtual function 14 of the first voice reports a value other than 0, virtual
 * function 22 of each voice is called and the attached sample is cleared too.
 * In every other case the sound is moved under a lock, with virtual function 13
 * of each voice called before with 1 and after with the value read from the
 * first voice. Returns 36 when flag 0x80 is set, 37 without a sound, else the
 * last error or 0. The original code tests for units 1, 2 and 4 before the
 * switch that tells them apart.
 */

typedef struct VirtualEntry {
    short delta;            /* 0x00 */
    short index;            /* 0x02 */
    int (*func)();          /* 0x04 */
} VirtualEntry;

typedef struct Voice {
    char pad_00[0x20];
    unsigned int flags;     /* 0x20 */
    char pad_24[0x28];
    VirtualEntry *vtable;   /* 0x4C */
} Voice;

typedef struct System {
    char pad_000[0x18];
    unsigned int thread;    /* 0x018 */
    char pad_01C[0xE14];
    void *lock_E30;         /* 0xE30 */
} System;

typedef struct Output {
    char pad_00[0x78];
    unsigned int flags;     /* 0x78 */
} Output;

typedef struct Codec {
    char pad_00[0xC4];
    int part;               /* 0xC4 */
} Codec;

typedef struct Entry {
    int index;              /* 0x00 */
    unsigned int length;    /* 0x04 */
} Entry;

typedef struct Sample {
    char pad_00[0x24];
    unsigned int length;    /* 0x24 */
} Sample;

typedef struct Sound {
    char pad_000[0x14];
    int format;             /* 0x014 */
    unsigned int mode;      /* 0x018 */
    char pad_01C[0x1C];
    unsigned int flags;     /* 0x038 */
    Codec *codec;           /* 0x03C */
    int channels;           /* 0x040 */
    char pad_044[0x04];
    float rate;             /* 0x048 */
    char pad_04C[0x38];
    struct Sound *field_84; /* 0x084 */
    char pad_088[0x0C];
    int part;               /* 0x094 */
    Entry *entries;         /* 0x098 */
    char pad_09C[0x70];
    int state;              /* 0x10C */
    char pad_110[0x38];
    Sample *sample;         /* 0x148 */
} Sound;

typedef struct Channel {
    System *system;         /* 0x00 */
    char pad_04[0x08];
    Output *output;         /* 0x0C */
    char pad_10[0x04];
    Sound *sound;           /* 0x14 */
    char pad_18[0x08];
    unsigned int flags;     /* 0x20 */
    char pad_24[0x04];
    unsigned int position;  /* 0x28 */
    char pad_2C[0x34];
    int field_60;           /* 0x60 */
    int field_64;           /* 0x64 */
    int field_68;           /* 0x68 */
    int field_6C;           /* 0x6C */
    char pad_70[0x0C];
    unsigned int wantedPosition; /* 0x7C */
    int wantedUnit;         /* 0x80 */
    int voiceCount;         /* 0x84 */
    Voice *voices[16];      /* 0x88 */
} Channel;

extern int func_00149F08(unsigned int *thread);
extern int func_0014A258(void *lock);
extern int func_0014A2C0(void *lock);
extern int func_0014F0E8(Sample *sample, unsigned int offset, unsigned int length);
extern int func_00151BE8(Sound *sound, int part, int immediate);
extern int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);
extern int func_0016FE50(Sound *sound, unsigned int position, int unit);
extern int func_00170230(Sound *sound);

int func_00161CB8(Channel *self, unsigned int position, unsigned int unit)
{
    int result = 0;
    Sound *sound;
    unsigned int thread;
    int paused;

    if (self->flags & 0x80) return 36;
    sound = self->sound;
    if (!self->sound) return 37;

    if (unit == 1 || unit == 2 || unit == 4) {
        switch (unit) {
        case 1:
            position = position / 1000.0f * self->sound->rate;
            unit = 2;
            break;
        case 2:
            break;
        case 4:
            func_001522D0(position, &position, sound->channels, sound->format);
            unit = 2;
            break;
        }
    }
    if (unit == 0x80000) {
        sound->part = sound->entries[position].index;
        position = 0;
        unit = 1;
    }

    if (unit != 2 || sound->part != sound->codec->part || (sound->flags & 0x10) ||
        ((self->flags & 0x40) && !(self->output->flags & 4))) {
        func_00149F08(&thread);
        self->voices[0]->vtable[14].func(
            (char *)self->voices[0] + self->voices[0]->vtable[14].delta, &paused);
        if ((sound->mode & 0x10000) && thread == self->system->thread) {
            sound->state = 7;
            if (paused) {
                int i;

                for (i = 0; i < self->voiceCount; i++) {
                    self->voices[i]->vtable[22].func(
                        (char *)self->voices[i] + self->voices[i]->vtable[22].delta, 0, 2);
                }
                func_0014F0E8(sound->sample, 0, sound->sample->length);
                self->voices[0]->flags |= 0x4000;
            }
            self->wantedPosition = position;
            self->wantedUnit = unit;
        } else {
            int i;

            func_0014A258(self->system->lock_E30);
            for (i = 0; i < self->voiceCount; i++) {
                self->voices[i]->vtable[13].func(
                    (char *)self->voices[i] + self->voices[i]->vtable[13].delta, 1);
            }
            result = func_0016FE50(sound, position, unit);
            if (!result) {
                for (i = 0; i < self->voiceCount; i++) {
                    self->voices[i]->vtable[22].func(
                        (char *)self->voices[i] + self->voices[i]->vtable[22].delta, 0, 2);
                }
                self->position = position;
                self->field_60 = 0;
                self->field_64 = 0;
                self->field_6C = 0;
                self->field_68 = 0;
                result = func_00170230(sound);
            }
            for (i = 0; i < self->voiceCount; i++) {
                self->voices[i]->vtable[13].func(
                    (char *)self->voices[i] + self->voices[i]->vtable[13].delta, paused);
            }
            func_0014A2C0(self->system->lock_E30);
        }
    } else if (sound->entries && sound->field_84 && sound->part != sound->field_84->part) {
        func_00151BE8(sound->field_84, sound->part, 1);
    }
    return result;
}
