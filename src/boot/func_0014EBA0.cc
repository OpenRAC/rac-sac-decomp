/* func_0014EBA0 -- 1348 bytes.
 *
 * FMOD::SoundI::read in the table of names of the executable: reads a part of a sound from
 * its file into the memory of the sound, in pieces of at most 16 KB that hold whole blocks.
 * A sound whose file holds one stream for every part is read part by part.
 * Returns 0 or an error number, and the amount read when the caller asks for it.
 * The length is divided by the number of parts like the position, but nothing reads the
 * result, so the compiler drops the division. The retail code shows it only in the store of
 * the first quotient, which stays in front of the branch that skips the loop; no form without
 * it matches.
 */

struct Description {
    char pad_000[0x114];
    unsigned int blockSize;     /* 0x114 */
    char pad_118[0x18];
};

struct CodecState {
    char pad_00[0x58];
    int (*describe)(CodecState *self, int index, Description *description); /* 0x58 */
};

class Plugin {
public:
    char pad_00[0x1C];
};

class Codec : public Plugin, public CodecState {
public:
    char pad_078[0x4C];
    int index;                  /* 0x0C4 */
    int unk_C8;
    unsigned int blockSize;     /* 0x0CC */
    char pad_0D0[0x30];
    int unk_100;                /* 0x100 */
};

class Sound {
public:
    int func_0014EBA0(unsigned int position, unsigned int length, unsigned int *read);

    char pad_000[0x14];
    int format;                 /* 0x014 */
    unsigned int flags;         /* 0x018 */
    int unk_1C;
    unsigned int position;      /* 0x020 */
    int unk_24;
    unsigned int length;        /* 0x028 */
    char pad_02C[0x10];
    Codec *codec;               /* 0x03C */
    int channels;               /* 0x040 */
    char pad_044[0x60];
    int partCount;              /* 0x0A4 */
    Sound *parts[34];           /* 0x0A8; the table of methods follows at 0x130 */

    virtual int v1();
    virtual int v2();
    virtual int v3();
    virtual int v4();
    virtual int v5();
    virtual int v6();
    virtual int v7();
    virtual int lock(unsigned int position, unsigned int length, void **first, void **second,
                     unsigned int *firstLength, unsigned int *secondLength);
    virtual int unlock(void *first, void *second, unsigned int firstLength, unsigned int secondLength);
    virtual int v10();
    virtual int v11();
    virtual int v12();
    virtual int v13();
    virtual int v14();
    virtual int v15();
    virtual int v16();
    virtual int v17();
    virtual int v18();
    virtual int v19();
    virtual int v20();
    virtual int v21();
    virtual int v22();
    virtual int v23();
    virtual int v24();
    virtual int v25();
    virtual int v26();
    virtual int v27();
    virtual int v28();
    virtual int v29();
    virtual int readData(void *data, unsigned int length, unsigned int *read);
};

extern "C" int func_00152170(unsigned int samples, unsigned int *bytes, int channels, int format);
extern "C" int func_001522D0(unsigned int bytes, unsigned int *samples, int channels, int format);

/* The part of a size that holds whole blocks, at least one block. */
static inline unsigned int WholeBlocks(unsigned int size, unsigned int blockSize)
{
    size /= blockSize;
    size *= blockSize;
    if (!size) return blockSize;
    return size;
}

int Sound::func_0014EBA0(unsigned int position, unsigned int length, unsigned int *read)
{
    Description description;
    unsigned int positionBytes;
    unsigned int lengthBytes;
    unsigned int step;
    unsigned int total;
    int result;

    this->position = position;
    if (flags & 0x200) {
        lengthBytes = length;
        positionBytes = position;
    } else {
        func_00152170(position, &positionBytes, channels, format);
        func_00152170(length, &lengthBytes, channels, format);
    }
    total = 0;
    if (read) *read = 0;

    result = codec->describe(codec, codec->index, &description);
    if (result) return result;
    step = 0x4000;
    if (flags & 0x80) {
        if (codec->blockSize) step = WholeBlocks(step, codec->blockSize);
    } else {
        if (description.blockSize) step = WholeBlocks(step, description.blockSize);
    }
    if (step > 0x4000) return 33;

    if (codec->unk_100 && partCount) {
        int i;

        position /= partCount;
        length /= partCount;
        for (i = 0; i < partCount; i++) {
            func_00152170(position, &positionBytes, channels, format);
            lengthBytes = parts[i]->length;
            while (lengthBytes) {
                void *first;
                void *second;
                unsigned int firstLength;
                unsigned int secondLength;
                unsigned int done = 0;
                unsigned int amount = lengthBytes;

                if (amount > step) amount = step;

                result = parts[i]->lock(positionBytes, amount, &first, &second, &firstLength,
                              &secondLength);
                if (result) return result;
                if (!firstLength && !secondLength) {
                    parts[i]->unlock(first, second, 0, 0);
                    return 19;
                }
                if (first && firstLength) {
                    unsigned int bytes = 0;

                    result = readData(first, firstLength, &bytes);
                    done = bytes;
                    if (result && result != 22) {
                        parts[i]->unlock(first, second, firstLength, secondLength);
                        return result;
                    }
                }
                if (second && secondLength) {
                    unsigned int bytes = 0;

                    result = readData(second, secondLength, &bytes);
                    if (result && result != 22) {
                        parts[i]->unlock(first, second, firstLength, secondLength);
                        return result;
                    }
                    done += bytes;
                }
                if (result == 22) lengthBytes = done;
                {
                    int error = parts[i]->unlock(first, second, firstLength, secondLength);

                    if (error) return error;
                }
                total += done;
                lengthBytes -= done;
                positionBytes += done;
            }
        }
    } else {
        while (lengthBytes) {
            void *first;
            void *second;
            unsigned int firstLength;
            unsigned int secondLength;
            unsigned int done = 0;
            unsigned int amount = lengthBytes;

            if (amount > step) amount = step;

            result = lock(positionBytes, amount, &first, &second, &firstLength, &secondLength);
            if (result) return result;
            if (!firstLength && !secondLength) {
                unlock(first, second, 0, 0);
                return 19;
            }
            if (first && firstLength) {
                unsigned int bytes = 0;

                result = readData(first, firstLength, &bytes);
                done = bytes;
                if (result && result != 22) {
                    unlock(first, second, firstLength, secondLength);
                    return result;
                }
            }
            if (second && secondLength) {
                unsigned int bytes = 0;

                result = readData(second, secondLength, &bytes);
                if (result && result != 22) {
                    unlock(first, second, firstLength, secondLength);
                    return result;
                }
                done += bytes;
            }
            if (result == 22) lengthBytes = done;
            {
                int error = unlock(first, second, firstLength, secondLength);

                if (error) return error;
            }
            total += done;
            lengthBytes -= done;
            positionBytes += done;
        }
    }
    if (read) func_001522D0(total, read, channels, format);
    return result;
}
