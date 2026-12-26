/* SOUNDDATA_LoadSoundBankXML__FPCcUiUi -- 656 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a sound bank description. The sounds of the banks of the file go in a new table from the
 * identifier of the sound to its number, unless the bank is already known. The number of sounds of
 * all the banks is returned and kept in the configuration entry of the bank. The retail code also
 * reads the name of every sound and does not use it.
 */

typedef struct BankFileData {
    char fileName[0x40];                    /* 0x00 */
    unsigned int banks;                     /* 0x40 */
    unsigned int fileId;                    /* 0x44 */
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

typedef struct TiXmlNode {
    int field_00;
} TiXmlNode;

typedef struct TiXmlElement {
    int field_00;                           /* 0x00 */
    TiXmlNode node;                         /* 0x04 */
} TiXmlElement;

typedef struct TiXmlDocument {
    int field_00;                           /* 0x000 */
    TiXmlNode node;                         /* 0x004 */
    char pad_008[0x9C8];                    /* 0x008 */
} TiXmlDocument;

extern TiXmlDocument *__13TiXmlDocumentPCc(TiXmlDocument *self, const char *name);
extern void _$_13TiXmlDocument(TiXmlDocument *self, int mode);
extern int LoadFile__13TiXmlDocument13TiXmlEncoding(TiXmlDocument *self, int encoding);
extern TiXmlElement *FirstChildElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);
extern TiXmlElement *NextSiblingElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);
extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern int QueryIntAttribute__C12TiXmlElementPCcPii(const TiXmlElement *self, const char *name, int *value, int fallback);
extern int FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(const BankMap *map, const unsigned int *key, int *last);
extern int FindIndex__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiRi(const TableMap *map, const unsigned int *key, int *last);
extern int FindIndex__t10ApeTBinMap2ZUiZUiRCUiRi(const HashMap *map, const unsigned int *key, int *last);
extern void Add__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiPt7ApeTMap2ZUiZUi(TableMap *map, const unsigned int *key, HashMap *value);
extern void Add__t10ApeTBinMap2ZUiZUiRCUiUi(HashMap *map, const unsigned int *key, unsigned int value);
extern BankMap g_soundConfigTable;
extern TableMap g_soundBankTableMap;
extern HashMap g_soundBankTable[];
extern int D_FE_000F4EF8;
extern const char D_FE_00117A70[];
extern const char D_FE_00117A78[];
extern const char D_FE_00117A88[];
extern const char D_FE_00117A98[];
extern const char D_FE_00117AA0[];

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

static __inline__ unsigned char HasTable(TableMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiRi(map, key, &map->last);
    if (i < 0) {
        return 0;
    }
    map->last = i;
    return 1;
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

/* The non-const overloads of TinyXML, inline over the const ones. */
static __inline__ TiXmlElement *FirstChildElement(TiXmlNode *self, const char *name)
{
    return FirstChildElement__C9TiXmlNodePCc(self, name);
}

static __inline__ TiXmlElement *NextSiblingElement(TiXmlNode *self, const char *name)
{
    return NextSiblingElement__C9TiXmlNodePCc(self, name);
}

int SOUNDDATA_LoadSoundBankXML__FPCcUiUi(const char *fileName, unsigned int bankId, unsigned int flags)
{
    TiXmlDocument doc;
    int total;

    __13TiXmlDocumentPCc(&doc, fileName);
    total = 0;
    if (LoadFile__13TiXmlDocument13TiXmlEncoding(&doc, 0)) {
        TiXmlElement *root = FirstChildElement(&doc.node, D_FE_00117A88);
        if (root != 0) {
            const char *bankTag = D_FE_00117A98;
            const char *soundTag = D_FE_00117AA0;
            TiXmlElement *bank;

            for (bank = FirstChildElement(&root->node, bankTag); bank != 0;
                 bank = NextSiblingElement(&bank->node, bankTag)) {
                if (!HasTable(&g_soundBankTableMap, &bankId)) {
                    HashMap *table = &g_soundBankTable[D_FE_000F4EF8];
                    int count = 0;
                    TiXmlElement *element;

                    for (element = FirstChildElement(&bank->node, soundTag); element != 0;
                         element = NextSiblingElement(&element->node, soundTag)) {
                        int id;

                        Attribute__C12TiXmlElementPCc(element, D_FE_00117A70);
                        id = 0;
                        QueryIntAttribute__C12TiXmlElementPCcPii(element, D_FE_00117A78, &id, 0);
                        if (!HasHash(table, (unsigned int *)&id)) {
                            Add__t10ApeTBinMap2ZUiZUiRCUiUi(table, (unsigned int *)&id, count);
                        }
                        count++;
                    }
                    total += count;
                    Add__t10ApeTBinMap2ZUiZPt7ApeTMap2ZUiZUiRCUiPt7ApeTMap2ZUiZUi(&g_soundBankTableMap, &bankId, table);
                    D_FE_000F4EF8++;
                }
            }
        }
    }
    if (HasBank(&g_soundConfigTable, &bankId)) {
        GetBank(&g_soundConfigTable, &bankId)->data = (void *)total;
    }
    _$_13TiXmlDocument(&doc, 2);
    return total;
}
