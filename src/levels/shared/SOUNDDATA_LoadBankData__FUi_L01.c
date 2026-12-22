/* SOUNDDATA_LoadBankData__FUi -- 280 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Loads the script of the sound bank with the given name hash and keeps its data in
 * the configuration table. Returns whether the data is available.
 */

/* Sound configuration tables: sorted maps from a name hash to a value. The maps
remember the index of the last entry found, which speeds up repeated searches. */
typedef struct BankFileData {
    char fileName[0x40];                    /* 0x00 */
    unsigned int banks;                     /* 0x40 */
    unsigned int flags;                     /* 0x44 */
    unsigned int index;                     /* 0x48 */
    void *data;                             /* 0x4C */
} BankFileData;

typedef struct BankPair {
    unsigned int key;
    BankFileData *value;
} BankPair;

typedef struct BankMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    BankPair *entries;                      /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
    int last;                               /* 0x1C */
} BankMap;

extern int FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(const BankMap *map, const unsigned int *key, int *last);
extern BankMap g_soundConfigTable;
extern int G_levelId;
extern const unsigned int D_L01_00255168[];

static __inline__ unsigned char HasBank(BankMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(map, key, &map->last);
    if (i < 0) {
        return 0;
    }
    map->last = i;
    return 1;
}

static __inline__ BankFileData *GetBank(BankMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(map, key, &map->last);
    if (i == -1) {
        return 0;
    }
    map->last = i;
    return map->entries[i].value;
}

extern const char *Make__9ApeStringPCce(const char *fmt, ...);
extern void *SOUNDDATA_LoadSoundBankXML__FPCcUiUi(const char *fileName, unsigned int banks, unsigned int flags);
extern const char D_L01_00298E88[];
extern const char D_L01_00298E90[];

unsigned char SOUNDDATA_LoadBankData__FUi(unsigned int bank)
{
    if (bank == 0x8146A11E || bank == 0x6DBE0EA3) {
        bank = D_L01_00255168[G_levelId];
    }
    if (HasBank(&g_soundConfigTable, &bank)) {
        BankFileData *file = GetBank(&g_soundConfigTable, &bank);
        if (file->fileName[0] != 0) {
            file->data = SOUNDDATA_LoadSoundBankXML__FPCcUiUi(Make__9ApeStringPCce(D_L01_00298E88, D_L01_00298E90, file->fileName), file->banks, file->flags);
            return file->data != 0;
        }
    }
    return 0;
}
