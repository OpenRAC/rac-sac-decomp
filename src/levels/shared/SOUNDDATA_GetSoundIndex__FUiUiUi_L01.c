/* SOUNDDATA_GetSoundIndex__FUiUiUi -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of a sound inside its bank, both given by name hash, or 0xFFFFFFFF
 * when the bank is unknown, is not the expected one, or does not hold the sound.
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

typedef struct HashPair {
    unsigned int key;
    unsigned int value;
} HashPair;

typedef struct HashMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    HashPair *entries;                      /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
    int last;                               /* 0x1C */
} HashMap;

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

typedef struct TablePair {
    unsigned int key;
    HashMap *value;
} TablePair;

typedef struct TableMap {
    unsigned short count;                   /* 0x00 */
    unsigned short capacity;                /* 0x02 */
    unsigned short elemSize;                /* 0x04 */
    void *f08;                              /* 0x08 */
    const char *name;                       /* 0x0C */
    TablePair *entries;                     /* 0x10 */
    unsigned int flags;                     /* 0x14 */
    int f18;                                /* 0x18 */
    int last;                               /* 0x1C */
} TableMap;

extern int FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(const BankMap *map, const unsigned int *key, int *last);
extern int FindIndex__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiRi(const TableMap *map, const unsigned int *key, int *last);
extern int FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(const HashMap *map, const unsigned int *key, int *last);
extern BankMap g_soundConfigTable;
extern TableMap g_soundBankTableMap;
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

static __inline__ HashMap *GetTable(TableMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i == -1) {
        return 0;
    }
    map->last = i;
    return map->entries[i].value;
}

static __inline__ unsigned char HasHash(HashMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i < 0) {
        return 0;
    }
    map->last = i;
    return 1;
}

static __inline__ unsigned int GetHash(HashMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i == -1) {
        return 0;
    }
    map->last = i;
    return map->entries[i].value;
}

unsigned int SOUNDDATA_GetSoundIndex__FUiUiUi(unsigned int bank, unsigned int sound, unsigned int bankIndex)
{
    if (bank == 0x8146A11E || bank == 0x6DBE0EA3) {
        bank = D_L01_00255168[G_levelId];
    }
    if (HasBank(&g_soundConfigTable, &bank) && GetBank(&g_soundConfigTable, &bank)->index == bankIndex) {
        HashMap *table = GetTable(&g_soundBankTableMap, &bank);
        if (table != 0 && HasHash(table, &sound)) {
            return GetHash(table, &sound);
        }
    }
    return 0xFFFFFFFF;
}
