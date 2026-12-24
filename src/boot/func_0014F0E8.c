/* func_0014F0E8 -- 448 bytes.
 *
 * A function of the boot executable at 0x0014F0E8; its placement is
 * listed in config/boot/bodies.tsv.
 *
 * Clears a part of the sound. offset and length count samples, or bytes when the
 * bit 0x200 of the mode is set. The part is locked, cleared and unlocked in
 * pieces of at most 0x4000 bytes, a multiple of the block size.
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
extern int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern void *func_001848AC(void *to, int value, unsigned int size);

#define LOCK(sound, offset, length, data1, data2, size1, size2) \
    (sound)->methods[8].call((char *)(sound) + (sound)->methods[8].delta, offset, length, data1, data2, size1, size2)
#define UNLOCK(sound, data1, data2, size1, size2) \
    (sound)->methods[9].call((char *)(sound) + (sound)->methods[9].delta, data1, data2, size1, size2)

static __inline__ void *GetState(Codec *codec)
{
    return codec ? codec->state : 0;
}

int func_0014F0E8(Sound *self, unsigned int offset, unsigned int length)
{
    Description description;
    unsigned int offsetBytes, lengthBytes;
    unsigned int blockSize, chunk;
    int result;
    self->position = offset;
    if (self->mode & 0x200) {
        offsetBytes = offset;
        lengthBytes = length;
    } else {
        func_00152170(offset, &offsetBytes, self->channels, self->format);
        func_00152170(length, &lengthBytes, self->channels, self->format);
    }
    result = self->codec->getDescription(GetState(self->codec), self->codec->index, &description);
    if (result) return result;
    chunk = 0x4000;
    if (self->mode & 0x80) {
        blockSize = self->codec->blockSize;
    } else {
        blockSize = description.blockSize;
    }
    if (blockSize) {
        chunk = chunk / blockSize * blockSize;
        if (!chunk) chunk = blockSize;
    }
    if (chunk > 0x4000) return 33;
    while (lengthBytes) {
        void *data1, *data2;
        unsigned int size1, size2;
        unsigned int done = 0;
        unsigned int size = lengthBytes;
        if (size > chunk) size = chunk;
        result = LOCK(self, offsetBytes, size, &data1, &data2, &size1, &size2);
        if (result) return result;
        if (data1 && size1) {
            func_001848AC(data1, 0, size1);
            done += size1;
        }
        if (data2 && size2) {
            func_001848AC(data2, 0, size2);
            done += size2;
        }
        result = UNLOCK(self, data1, data2, size1, size2);
        if (result) return result;
        lengthBytes -= done;
        offsetBytes += done;
    }
    return 0;
}
