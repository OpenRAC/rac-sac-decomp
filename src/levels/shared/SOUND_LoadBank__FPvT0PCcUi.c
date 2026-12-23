/* SOUND_LoadBank__FPvT0PCcUi -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a sound bank: turns its offsets into addresses, creates one sound per
 * entry (from memory, or as a stream of the named file) and registers the bank
 * under its key. Returns whether the sound system was available.
 */

typedef struct System System;
typedef struct Sound Sound;

typedef struct FMOD_CREATESOUNDEXINFO {
    int size;                               /* 0x00 */
    unsigned int length;                    /* 0x04 */
    unsigned int fileOffset;                /* 0x08 */
    int numChannels;                        /* 0x0C */
    int defaultFrequency;                   /* 0x10 */
    int format;                             /* 0x14 */
    int rest[21];
} FMOD_CREATESOUNDEXINFO;

typedef struct SoundEntry {
    unsigned int flags;                     /* 0x00: 1 looping, 2 positional */
    union {
        unsigned int offset;                /* in the file */
        Sound *sound;                       /* once loaded */
    } u;                                    /* 0x04 */
} SoundEntry;

typedef struct SOUND_SoundBank {
    char pad_00[0x8];
    unsigned int dataOffset;                /* 0x08 */
    unsigned int dataSize;                  /* 0x0C */
    char pad_10[0x2];
    unsigned short flags;                   /* 0x12: 1 streamed */
    unsigned int unk_14;                    /* 0x14 */
    char pad_18[0x8];
    unsigned int unk_20;                    /* 0x20 */
    unsigned int soundCount;                /* 0x24 */
    SoundEntry *sounds;                     /* 0x28 */
    char *data;                             /* 0x2C */
} SOUND_SoundBank;

typedef struct SoundBankMap SoundBankMap;

extern System *SOUND_GetSystem__Fv(void);
extern void *memset(void *dst, int value, unsigned int size);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int createSound__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(System *self,
    const char *name, unsigned int mode, FMOD_CREATESOUNDEXINFO *info, Sound **sound);
extern void Add__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiP15SOUND_SoundBank(SoundBankMap *self,
    const unsigned int *key, SOUND_SoundBank *bank);
extern SoundBankMap D_FE_0013F9E0;
extern const char D_FE_00117610[];
extern const char D_FE_001175B0[];

static __inline__ int IsInMemory(const SOUND_SoundBank *bank)
{
    return !(unsigned char)(bank->flags & 1);
}

/* The length of a sound: up to the next one, or to the end of the data for the last. */
static __inline__ unsigned int GetLength(const SOUND_SoundBank *bank, unsigned int i)
{
    const SoundEntry *entry = &bank->sounds[i];

    return (i < bank->soundCount - 1 ? entry[1].u.offset : bank->dataSize) - entry->u.offset;
}

static __inline__ int Not(int value)
{
    return !(unsigned char)value;
}

static __inline__ void SetLooping(SoundEntry *entry, int looping)
{
    if (looping) {
        entry->flags |= 1;
    } else {
        entry->flags &= ~1;
    }
}

int SOUND_LoadBank__FPvT0PCcUi(void *file, void *data, const char *name, unsigned int key)
{
    SOUND_SoundBank *bank = (SOUND_SoundBank *)file;
    int loaded = 0;
    System *system = SOUND_GetSystem__Fv();

    if (system != 0) {
        FMOD_CREATESOUNDEXINFO info;
        unsigned int i;

        if (data == 0) {
            data = (char *)bank + bank->dataOffset;
        }
        loaded = 1;
        bank->unk_14 += (unsigned int)bank;
        bank->unk_20 += (unsigned int)bank;
        bank->sounds = (SoundEntry *)((unsigned int)bank->sounds + (unsigned int)bank);
        if (IsInMemory(bank)) {
            bank->data = data;
        }
        memset(&info, 0, sizeof(info));
        info.size = sizeof(info);
        if (IsInMemory(bank)) {
            info.format = 8;
        }
        for (i = 0; i < bank->soundCount; i++) {
            SoundEntry *entry = &bank->sounds[i];
            const char *source;
            unsigned int mode;

            info.length = GetLength(bank, i);
            mode = 0x8000020;
            mode |= (entry->flags & 1) ? 2 : 1;
            if (entry->flags & 2) {
                mode |= 0x10;
            } else {
                mode |= 0x8;
            }
            if (IsInMemory(bank)) {
                unsigned int loopBit;
                int loops;

                mode |= 0x900;
                source = bank->data + entry->u.offset;
                /* The loop bit of the last but one sample block. */
                loopBit = (((const unsigned char *)source)[info.length - 0x1F] >> 1) & 1;
                loops = loopBit != 0;
                if ((entry->flags & 1) ? Not(loops) : loops) {
                    Warn__6ApeLogPCce(D_FE_00117610, name, i);
                    SetLooping(entry, loopBit);
                    mode &= ~3;
                    if (loopBit) {
                        mode |= 2;
                    } else {
                        mode |= 1;
                    }
                }
            } else {
                mode |= 0x80;
                source = name;
                info.fileOffset = (unsigned int)(bank->data + entry->u.offset);
            }
            createSound__Q24FMOD6SystemPCcUiP22FMOD_CREATESOUNDEXINFOPPQ24FMOD5Sound(system, source, mode, &info,
                                                                                    &entry->u.sound);
        }
        Add__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiP15SOUND_SoundBank(&D_FE_0013F9E0, &key, bank);
    } else {
        Warn__6ApeLogPCce(D_FE_001175B0);
    }
    return loaded;
}
