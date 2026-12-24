/* func_0014E9C0 -- 480 bytes.
 *
 * A function of the boot executable at 0x0014E9C0; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Makes a new sound from the entry index of this one. The entry is described by
 * the codec, the sound is made with func_00154BD0 and shares the codec, the codec
 * is reset and moved to the entry, and unless the bit 0x2000 of mode is set the
 * sound is filled with func_0014EBA0. Returns 36 without entries, 37 for a wrong
 * index, otherwise the first error or 0; the code 22 of the last steps is no
 * error.
 * The original code tests the codec for null when it passes the address of its part
 * at offset 0x1C, although it has already read through it.
 */

typedef struct Method {
    short delta;
    short index;
    int (*call)();
} Method;
typedef struct Description {
    char pad_000[0x114];
    unsigned int blockSize;
    char pad_118[0x18];
} Description;
typedef struct Sound Sound;
typedef struct Codec {
    char pad_000[0x1C];
    char state[0x54];
    int (*soundCreate)(void *state, int index, Sound *sound);
    int (*getDescription)(void *state, int index, Description *description);
    char pad_078[0x20];
    int (*reset)(void *state);
    char pad_09C[0x28];
    int index;
    char pad_0C8[0x4];
    unsigned int blockSize;
    char pad_0D0[0x8];
    void *buffer;
    char pad_0DC[0x8];
    unsigned int bufferSize;
    int field_0E8;
    char pad_0EC[0x14];
    int field_100;
} Codec;
struct Sound {
    char pad_000[0x10];
    int field_010;
    int format;
    int mode;
    char pad_01C[0x4];
    unsigned int position;
    unsigned int length;
    unsigned int lengthBytes;
    char pad_02C[0x10];
    Codec *codec;
    int channels;
    char pad_044[0x44];
    int subSoundCount;
    char pad_08C[0x18];
    int interleaveCount;
    Sound *subSounds[19];
    void *system;
    char pad_0F8[0x30];
    int (*callback)(Sound *self, int index, int unk, int kind);
    char pad_12C[0x4];
    Method *methods;
};
extern int func_00154BD0(void *system, int mode, Description *description, Sound **sound);
extern int func_00163250(Codec *codec, int index, int unk, int kind);
extern int func_0014EBA0(Sound *self, unsigned int offset, unsigned int length, unsigned int *read);
extern int func_00152F60(Sound *self, int value);
extern void *func_001848AC(void *to, int value, unsigned int size);

static __inline__ void *GetState(Codec *codec)
{
    return codec ? codec->state : 0;
}

static __inline__ void Reset(Codec *codec)
{
    codec->field_0E8 = 0;
    if (codec->buffer) func_001848AC(codec->buffer, 0, codec->bufferSize);
    if (codec->reset) codec->reset(codec->state);
}

int func_0014E9C0(Sound *self, int index, int mode)
{
    Description description;
    Sound *sound = 0;
    int result;
    if (!self->subSoundCount) return 36;
    if (index < 0 || index >= self->subSoundCount) return 37;
    result = self->codec->getDescription(GetState(self->codec), index, &description);
    if (result) return result;
    result = func_00154BD0(self->system, mode, &description, &sound);
    if (result) return result;
    sound->field_010 = self->field_010;
    sound->codec = self->codec;
    if (self->codec->soundCreate) {
        result = self->codec->soundCreate(GetState(self->codec), index, sound);
        if (result) return result;
    }
    Reset(self->codec);
    result = func_00163250(self->codec, index, 0, 2);
    if (result) return result;
    if (self->callback) self->callback(self, index, 0, 2);
    if (!(mode & 0x2000)) {
        result = func_0014EBA0(sound, 0, sound->length, 0);
        if (result && result != 22) return result;
    }
    result = self->methods[20].call((char *)self + self->methods[20].delta, index, sound);
    if (result) return result;
    result = func_00152F60(sound, 0);
    if (result && result != 22) return result;
    return 0;
}
