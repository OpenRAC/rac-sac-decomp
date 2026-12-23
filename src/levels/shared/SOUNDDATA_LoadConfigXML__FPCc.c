/* SOUNDDATA_LoadConfigXML__FPCc -- 484 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the sound configuration file and registers every bank file it lists, both by
 * bank name hash and by file id.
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
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern int FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(const BankMap *map, const unsigned int *key, int *last);
extern void Add__t10ApeTBinMap2ZUiZP12BankFileDataRCUiP12BankFileData(BankMap *map, const unsigned int *key, BankFileData *value);
extern BankMap g_soundConfigTable;
extern BankFileData g_soundConfigData[];
extern int D_FE_000F4EF4;
extern const char D_FE_00117A50[];
extern const char D_FE_00117A60[];
extern const char D_FE_00117A70[];
extern const char D_FE_00117A78[];
extern const char D_FE_00117A80[];

static __inline__ unsigned char HasBank(BankMap *map, const unsigned int *key)
{
    int i = FindIndex__t10ApeTBinMap2ZUiZP12BankFileDataRCUiRi(map, key, &map->last);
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

void SOUNDDATA_LoadConfigXML__FPCc(const char *fileName)
{
    TiXmlDocument doc;

    __13TiXmlDocumentPCc(&doc, fileName);
    if (LoadFile__13TiXmlDocument13TiXmlEncoding(&doc, 0)) {
        TiXmlElement *root = FirstChildElement(&doc.node, D_FE_00117A50);
        if (root != 0) {
            const char *tag = D_FE_00117A60;
            int index = 0;
            TiXmlElement *element;

            for (element = FirstChildElement(&root->node, tag); element != 0;
                 element = NextSiblingElement(&element->node, tag)) {
                const char *name = Attribute__C12TiXmlElementPCc(element, D_FE_00117A70);
                BankFileData *bank = &g_soundConfigData[D_FE_000F4EF4++];

                Strncpy__9ApeStringPcPCci(bank->fileName, name, sizeof(bank->fileName));
                QueryIntAttribute__C12TiXmlElementPCcPii(element, D_FE_00117A78, (int *)&bank->banks, 0);
                QueryIntAttribute__C12TiXmlElementPCcPii(element, D_FE_00117A80, (int *)&bank->fileId, 0);
                bank->index = index++;
                if (!HasBank(&g_soundConfigTable, &bank->banks)) {
                    Add__t10ApeTBinMap2ZUiZP12BankFileDataRCUiP12BankFileData(&g_soundConfigTable, &bank->banks, bank);
                }
                if (!HasBank(&g_soundConfigTable, &bank->fileId)) {
                    Add__t10ApeTBinMap2ZUiZP12BankFileDataRCUiP12BankFileData(&g_soundConfigTable, &bank->fileId, bank);
                }
            }
        }
    }
    _$_13TiXmlDocument(&doc, 2);
}
