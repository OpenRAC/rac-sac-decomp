/* SOUND_LoadBank__FPCcUi -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads a sound bank file: checks its header, reads the bank and, unless the bank is
 * streamed, its sample data, then registers it under the given id.
 */

typedef struct System System;
typedef struct SOUND_SoundBank SOUND_SoundBank;

typedef struct SoundBankPair {
    unsigned int key;
    SOUND_SoundBank *value;
} SoundBankPair;

typedef struct SoundBankMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    SoundBankPair *entries;                 /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
    int last;                               /* 0x1C */
} SoundBankMap;

typedef struct SoundBankHeader {
    char magic[4];                          /* 0x00 */
    char platform[4];                       /* 0x04 */
    unsigned int bankSize;                  /* 0x08 */
    unsigned int sampleSize;                /* 0x0C */
    unsigned char versionMajor;             /* 0x10 */
    unsigned char versionMinor;             /* 0x11 */
    unsigned short flags;                   /* 0x12: 1 streamed, 0x8000 owns its memory */
    char pad_14[0x1C];                      /* 0x14 */
} SoundBankHeader;                          /* size 0x30 */

struct ApeFile;

typedef struct FileVtable {
    char pad_00[0x10];                      /* 0x00 */
    short closeDelta;                       /* 0x10 */
    short closeIndex;                       /* 0x12 */
    int (*close)(void *self);              /* 0x14 */
    short readDelta;                        /* 0x18 */
    short readIndex;                        /* 0x1A */
    unsigned int (*read)(void *self, void *buffer, unsigned int size, int async); /* 0x1C */
} FileVtable;

typedef struct ApeFile {
    char pad_000[0x110];                    /* 0x000 */
    const FileVtable *vtable;               /* 0x110 */
} ApeFile;

extern System *SOUND_GetSystem__Fv(void);
extern int FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(const SoundBankMap *map, const unsigned int *key, int *last);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern int Strncmp__9ApeStringPCcT1i(const char *a, const char *b, int n);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *block, int pool);
extern void *memcpy(void *dst, const void *src, unsigned int size);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern int SOUND_LoadBank__FPvT0PCcUi(void *bank, void *samples, const char *name, unsigned int id);
extern SoundBankMap D_FE_0013F9E0;
extern const char D_FE_00117380[];
extern const char D_FE_00117388[];
extern const char D_FE_00117390[];
extern const char D_FE_001173C8[];
extern const char D_FE_00117410[];
extern const char D_FE_00117458[];
extern const char D_FE_001174A0[];
extern const char D_FE_001174E8[];
extern const char D_FE_00117520[];
extern const char D_FE_00117558[];
extern const char D_FE_00117588[];
extern const char D_FE_001175B0[];

static __inline__ unsigned char HasBank(SoundBankMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(map, key, &map->last);
    if (i < 0) {
        return 0;
    }
    map->last = i;
    return 1;
}

static __inline__ unsigned int Read(ApeFile *file, void *buffer, unsigned int size)
{
    return file->vtable->read((char *)file + file->vtable->readDelta, buffer, size, 0);
}

static __inline__ int Close(ApeFile *file)
{
    return file->vtable->close((char *)file + file->vtable->closeDelta);
}

static __inline__ void CopyMemory(void *dst, const void *src, unsigned int size)
{
    memcpy(dst, src, size);
}

static __inline__ unsigned char NeedsSamples(const SoundBankHeader *bank)
{
    return !(unsigned char)(bank->flags & 1);
}

int SOUND_LoadBank__FPCcUi(const char *name, unsigned int id)
{
    int loaded = 0;

    if (SOUND_GetSystem__Fv() != 0) {
        if (!HasBank(&D_FE_0013F9E0, &id)) {
            ApeFile *file = Open__7ApeFilePCcT1(name, D_FE_00117380);
            if (file != 0) {
                SoundBankHeader header;

                if (Read(file, &header, sizeof(header)) == sizeof(header)) {
                    if (Strncmp__9ApeStringPCcT1i(header.magic, D_FE_00117388, 4) == 0) {
                        if (Strncmp__9ApeStringPCcT1i(header.platform, D_FE_00117390, 4) == 0) {
                            if (header.versionMajor == 2 && header.versionMinor == 2) {
                                SoundBankHeader *bank = _Alloc__6ApeMemUi10ApeMemPooli(header.bankSize, 0, 16);
                                if (bank != 0 && Read(file, bank + 1, header.bankSize - sizeof(header)) == header.bankSize - sizeof(header)) {
                                    void *samples;

                                    CopyMemory(bank, &header, sizeof(header));
                                    loaded = 1;
                                    samples = 0;
                                    if (NeedsSamples(bank)) {
                                        samples = _Alloc__6ApeMemUi10ApeMemPooli(bank->sampleSize, 0, 16);
                                        if (samples == 0 || Read(file, samples, bank->sampleSize) != bank->sampleSize) {
                                            Warn__6ApeLogPCce(D_FE_001173C8, name, bank->sampleSize);
                                            loaded = 0;
                                        }
                                    }
                                    if (loaded) {
                                        loaded = SOUND_LoadBank__FPvT0PCcUi(bank, samples, name, id);
                                        if (loaded) {
                                            bank->flags |= 0x8000;
                                        }
                                    }
                                    if (samples != 0) {
                                        _Free__6ApeMemPv10ApeMemPool(samples, 0);
                                    }
                                    if (!loaded) {
                                        _Free__6ApeMemPv10ApeMemPool(bank, 0);
                                    }
                                } else {
                                    Warn__6ApeLogPCce(D_FE_00117410, name, header.bankSize);
                                }
                            } else {
                                Warn__6ApeLogPCce(D_FE_00117458, name, header.versionMajor, header.versionMinor, 2, 2);
                            }
                        } else {
                            Warn__6ApeLogPCce(D_FE_001174A0, name, header.platform[0], header.platform[1],
                                              header.platform[2], header.platform[3], D_FE_00117390);
                        }
                    } else {
                        Warn__6ApeLogPCce(D_FE_001174E8, name, D_FE_00117388);
                    }
                } else {
                    Warn__6ApeLogPCce(D_FE_00117520, name);
                }
                Close(file);
            } else {
                Warn__6ApeLogPCce(D_FE_00117558, name);
            }
        } else {
            Warn__6ApeLogPCce(D_FE_00117588, id);
        }
    } else {
        Warn__6ApeLogPCce(D_FE_001175B0);
    }
    return loaded;
}
