/* LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds a sound asset in the loaded sound banks and fills in its handle. The
 * functions that follow it read the chunks of a sound bank file (container,
 * header and data) and install the file callbacks of the sound system.
 */

typedef unsigned int u32;

typedef struct CReader CReader;
typedef struct ApeMemStack ApeMemStack;
typedef struct FMOD_System FMOD_System;

typedef struct SoundData {
    int unk_00;
    void *data;                             /* 0x04 */
} SoundData;

typedef struct SoundAsset {
    u32 id;                                 /* 0x00 */
    char pad_04[8];
    unsigned short dataIndex;               /* 0x0C */
    unsigned short unk_0E;
} SoundAsset;

typedef struct SOUND_SoundBank {
    char id[4];                             /* 0x00 */
    char platform[4];                       /* 0x04 */
    u32 headerSize;                         /* 0x08 */
    int unk_0C;
    unsigned short version;                 /* 0x10 */
    unsigned short flags;                   /* 0x12 */
    char pad_14[8];
    u32 assetCount;                         /* 0x1C */
    SoundAsset *assets;                     /* 0x20 */
    int unk_24;
    SoundData *data;                        /* 0x28 */
} SOUND_SoundBank;

typedef struct SOUND_ASSET_HANDLE {
    SOUND_SoundBank *bank;                  /* 0x00 */
    u32 index;                              /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct BankMapEntry {
    u32 key;                                /* 0x00 */
    SOUND_SoundBank *value;                 /* 0x04 */
} BankMapEntry;

typedef struct BankMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    char pad_04[0xC];
    BankMapEntry *items;                    /* 0x10 */
    int flags;                              /* 0x14 */
    int unk_18;
    int last;                               /* 0x1C */
} BankMap;

/* The header chunk of a sound bank file. */
typedef struct BankFileHeader {
    unsigned char unk_00;
    signed char name[0x20];                 /* 0x01 */
    unsigned char fileName[0x40];           /* 0x21 */
} BankFileHeader;

extern int G_levelId;
extern u32 D_L11_002B5D88[];                /* the level's own sound bank, by level */
extern BankMap D_L11_003374E0;              /* the loaded sound banks */
extern const char *D_L11_0033FBCC;          /* file name of the bank being loaded */
extern u32 D_L11_0033FBC8;                  /* signature of the bank being loaded */
extern BankFileHeader D_L11_00335AA0;
extern int D_L11_00335B04;                  /* the header has been constructed */
extern const char D_L11_002B20E8[];
extern const char D_L11_002B2140[];
extern const char D_L11_002B2188[];
extern const char D_L11_002B1B88[];
extern const char D_L11_002B1B90[];
extern const char D_L11_002B21F8[];
extern const char D_L11_002B1C58[];
extern const char D_L11_002B1CA0[];
extern const char D_L11_002B1CE8[];

extern void Warn__6ApeLogPCce(const char *format, ...);
extern int FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(BankMap *self, const u32 *key, int *result);
extern int Process__Q23IFF7CReaderPv(CReader *reader, void *object);
extern void Read__Q23IFF7CReaderRUcPCc(CReader *reader, unsigned char *value, const char *name);
extern int Read__Q23IFF7CReaderRScPCc(CReader *reader, signed char *value, const char *name);
extern u32 Read__Q23IFF7CReaderPvUi(CReader *reader, void *data, u32 size);
extern u32 GetChunkSize__CQ23IFF7CReader(const CReader *reader);
extern u32 SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern void *memset(void *dst, int value, u32 size);
extern void *memcpy(void *dst, const void *src, u32 size);
extern ApeMemStack *GetTempAllocator__9ApeMemMgrv(void);
extern void *Alloc__11ApeMemStackUi(ApeMemStack *self, u32 size);
extern void Free__11ApeMemStackPv(ApeMemStack *self, void *block);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(u32 size, int pool, int alignment);
extern int Strncmp__9ApeStringPCcT1i(const char *a, const char *b, int count);
extern int SOUND_LoadBank__FPvT0PCcUi(void *header, void *data, const char *name, u32 signature);
extern FMOD_System *SOUND_GetSystem__Fv(void);
extern int SoundFileOpenCB__FPCciPUiPPvT3(const char *name, int unicode, u32 *size, void **handle, void **user);
extern int SoundFileCloseCB__FPvT0(void *handle, void *user);
extern int SoundFileReadCB__FPvT0UiPUiT0(void *handle, void *buffer, u32 size, u32 *bytesRead, void *user);
extern int SoundFileSeekCB__FPvUiT0(void *handle, u32 position, void *user);
extern int setFileSystem__Q24FMOD6SystemPFPCciPUiPPvPPv_11FMOD_RESULTPFPvPv_11FMOD_RESULTPFPvPvUiPUiPv_11FMOD_RESULTPFPvUiPv_11FMOD_RESULTi(
    FMOD_System *self,
    int (*open)(const char *, int, u32 *, void **, void **),
    int (*close)(void *, void *),
    int (*read)(void *, void *, u32, u32 *, void *),
    int (*seek)(void *, u32, void *),
    int blockSize);

/* The bank stored under a key, or 0; the map remembers the entry it found. */
static __inline__ SOUND_SoundBank *FindBank(BankMap *map, const u32 *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP15SOUND_SoundBankRCUiRi(map, key, &map->last);

    if (index == -1)
        return 0;
    map->last = index;
    return map->items[index].value;
}

int LLSOUND_GetSoundPointer__FUiUiR18SOUND_ASSET_HANDLE(u32 bankId, u32 assetId, SOUND_ASSET_HANDLE *handle)
{
    SOUND_SoundBank *bank;

    if (bankId == 0x8146A11E || bankId == 0x6DBE0EA3)
        bankId = D_L11_002B5D88[G_levelId];
    if (bankId == 0xB2BE971B)
        bankId = 0x2560FE47;
    else if (bankId == 0x59E3B0B2)
        bankId = 0xFD27C2EC;

    bank = FindBank(&D_L11_003374E0, &bankId);
    if (bank != 0) {
        u32 i;

        for (i = 0; i < bank->assetCount; i++) {
            if (bank->assets[i].id == assetId) {
                if (bank->data[bank->assets[i].dataIndex].data != 0) {
                    handle->bank = bank;
                    handle->index = i;
                    return 1;
                }
                Warn__6ApeLogPCce(D_L11_002B20E8, assetId, bankId);
                break;
            }
        }
        Warn__6ApeLogPCce(D_L11_002B2140, bankId, assetId);
    } else {
        Warn__6ApeLogPCce(D_L11_002B2188, bankId, assetId);
    }
    handle->bank = 0;
    return 0;
}

/* Reads the container chunk of a sound bank file. */
int func_L11_066680(CReader *reader, void *object)
{
    D_L11_0033FBC8 = 0;
    D_L11_0033FBCC = 0;
    Process__Q23IFF7CReaderPv(reader, 0);
    return 1;
}

static __inline__ void ConstructBankFileHeader(BankFileHeader *self)
{
    memset(self, 0, sizeof(BankFileHeader));
}

/* The fields follow a version byte, which is not kept. */
static __inline__ void ReadBankFileHeader(CReader *reader, BankFileHeader *header)
{
    unsigned char version;
    u32 i;
    u32 j;

    Read__Q23IFF7CReaderRUcPCc(reader, &version, 0);
    for (i = 0; i < 0x20; i++)
        Read__Q23IFF7CReaderRScPCc(reader, &header->name[i], 0);
    for (j = 0; j < 0x40; j++)
        Read__Q23IFF7CReaderRUcPCc(reader, &header->fileName[j], 0);
}

/* Reads the header chunk: the name and the file name of the bank. */
int func_L11_0666B0(CReader *reader, void *object)
{
    if (D_L11_00335B04 == 0) {
        ConstructBankFileHeader(&D_L11_00335AA0);
        D_L11_00335B04 = 1;
    }
    ReadBankFileHeader(reader, &D_L11_00335AA0);
    D_L11_0033FBC8 = SIG_CalcCaseInsensitiveSignature__FPCc((const char *)D_L11_00335AA0.name);
    D_L11_0033FBCC = (const char *)D_L11_00335AA0.fileName;
    return 1;
}

/* Reads the data chunk: checks the bank and loads it with a copy of its header. */
int func_L11_0667A0(CReader *reader, void *object)
{
    u32 size = GetChunkSize__CQ23IFF7CReader(reader);
    int loaded;
    SOUND_SoundBank *file;

    if (size == 0)
        return 0;
    loaded = 0;
    file = Alloc__11ApeMemStackUi(GetTempAllocator__9ApeMemMgrv(), size);
    Read__Q23IFF7CReaderPvUi(reader, file, size);
    if (Strncmp__9ApeStringPCcT1i(file->id, D_L11_002B1B88, 4) == 0) {
        if (Strncmp__9ApeStringPCcT1i(file->platform, D_L11_002B1B90, 4) == 0) {
            if (file->version == 0x202) {
                SOUND_SoundBank *header = _Alloc__6ApeMemUi10ApeMemPooli(file->headerSize, 0, 16);

                if (header != 0) {
                    memcpy(header, file, file->headerSize);
                    if (SOUND_LoadBank__FPvT0PCcUi(header, (char *)file + file->headerSize, D_L11_0033FBCC, D_L11_0033FBC8)) {
                        header->flags |= 0x8000;
                        loaded = 1;
                    }
                } else {
                    Warn__6ApeLogPCce(D_L11_002B21F8, D_L11_0033FBCC);
                }
            } else {
                Warn__6ApeLogPCce(D_L11_002B1C58, D_L11_0033FBCC, ((unsigned char *)&file->version)[0], ((unsigned char *)&file->version)[1], 2, 2);
            }
        } else {
            Warn__6ApeLogPCce(D_L11_002B1CA0, D_L11_0033FBCC, file->platform[0], file->platform[1], file->platform[2], file->platform[3], D_L11_002B1B90);
        }
    } else {
        Warn__6ApeLogPCce(D_L11_002B1CE8, D_L11_0033FBCC, D_L11_002B1B88);
    }
    Free__11ApeMemStackPv(GetTempAllocator__9ApeMemMgrv(), file);
    D_L11_0033FBC8 = 0;
    D_L11_0033FBCC = 0;
    return loaded;
}

/* Installs the file callbacks of the sound system, or restores its own. */
void func_L11_066998(int enable)
{
    FMOD_System *system = SOUND_GetSystem__Fv();

    if (system != 0) {
        if (enable)
            setFileSystem__Q24FMOD6SystemPFPCciPUiPPvPPv_11FMOD_RESULTPFPvPv_11FMOD_RESULTPFPvPvUiPUiPv_11FMOD_RESULTPFPvUiPv_11FMOD_RESULTi(
                system, SoundFileOpenCB__FPCciPUiPPvT3, SoundFileCloseCB__FPvT0, SoundFileReadCB__FPvT0UiPUiT0, SoundFileSeekCB__FPvUiT0, -1);
        else
            setFileSystem__Q24FMOD6SystemPFPCciPUiPPvPPv_11FMOD_RESULTPFPvPv_11FMOD_RESULTPFPvPvUiPUiPv_11FMOD_RESULTPFPvUiPv_11FMOD_RESULTi(system, 0, 0, 0, 0, -1);
    }
}
