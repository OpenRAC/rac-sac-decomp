/* LOADER_LoadIgnoreData__FPCc -- 1028 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the file that lists, for the named level, the shrubs and the ties that are not to be
 * drawn, and makes the two lists of them. Each entry is the number of the list in the file
 * and the number of the object in that list. Does nothing for a level without such a file.
 *
 * As in the retail code, the number of the object is also cleared at the start, although it is
 * cleared again in front of each list before anything reads it.
 */

class ApeLevelDef;

struct LevelDefEntry {
    unsigned int key;                   /* 0x00 */
    ApeLevelDef *value;                 /* 0x04 */
};

struct LevelDefMap {
    char pad_00[0x10];
    LevelDefEntry *items;               /* 0x10 */
    int flags;                          /* 0x14 */
    int unk_18;                         /* 0x18 */
    int current;                        /* 0x1C */
};

struct IgnoreDataFile {
    ApeLevelDef *level;                 /* 0x00 */
    char name[0x98];                    /* 0x04 */
};

struct LOADER_IgnoreData {
    unsigned short list;                /* 0x00 */
    unsigned short item;                /* 0x02 */
};

enum TiXmlEncoding { TIXML_ENCODING_UNKNOWN };

class TiXmlElement;

class TiXmlNode {
public:
    const TiXmlElement *FirstChildElement(const char *name) const;
    TiXmlElement *FirstChildElement(const char *name) { return const_cast<TiXmlElement *>(const_cast<const TiXmlNode *>(this)->FirstChildElement(name)); }
    const TiXmlElement *NextSiblingElement(const char *name) const;
    TiXmlElement *NextSiblingElement(const char *name) { return const_cast<TiXmlElement *>(const_cast<const TiXmlNode *>(this)->NextSiblingElement(name)); }
    int unk;
};

class TiXmlBase {
public:
    int unk_00;
};

class TiXmlElement : public TiXmlBase, public TiXmlNode {
};

class TiXmlDocument : public TiXmlBase, public TiXmlNode {
public:
    int unk_08[0x272];
    TiXmlDocument(const char *name);
    ~TiXmlDocument();
    bool LoadFile(TiXmlEncoding encoding);
};

extern "C" {
extern LevelDefMap _11ApeLevelDef$s_levelDef;
extern const char D_FE_00124F98[];
extern const char D_FE_00124FA8[];
extern const char D_FE_00124FB0[];
extern const char D_FE_00124FB8[];
extern const char D_FE_00124FC8[];
extern const char D_FE_00124FD0[];
extern const char D_FE_00124FD8[];
extern const char D_FE_00124FE0[];
extern const char D_FE_00124FE8[];

extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(LevelDefMap *map, const unsigned int *key, int *index);
extern int Sprintf__9ApeStringPcPCce(char *out, const char *format, ...);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void _Free__6ApeMemPv10ApeMemPool(void *memory, int pool);
struct LoaderArray;
extern void Destroy__12ApeArrayBase(void *self);
extern int Append__t9ApeTArray1Z17LOADER_IgnoreDataRC17LOADER_IgnoreData(LoaderArray *self, const LOADER_IgnoreData *item);
extern int QueryBoolAttribute__C12TiXmlElementPCcPbb(const TiXmlElement *self, const char *name, unsigned char *value, int fallback);
}

/* An array that grows; it takes and gives back its own memory from the default pool. */
struct LoaderArray {
    LOADER_IgnoreData *items;           /* 0x00 */
    unsigned short count;               /* 0x04 */
    unsigned short capacity;            /* 0x06 */
    unsigned int growSize : 30;         /* 0x08 */
    unsigned int clear : 1;
    unsigned int flag : 1;
    unsigned short itemSize;            /* 0x0C */
    void *allocator;                    /* 0x10 */

    LoaderArray() : items(0), count(0), capacity(0), growSize(0), clear(0), flag(0), allocator(0), itemSize(sizeof(LOADER_IgnoreData)) {}
    void *operator new(unsigned int size) { return _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16); }
    void operator delete(void *memory) { _Free__6ApeMemPv10ApeMemPool(memory, 0); }
    ~LoaderArray() { Destroy__12ApeArrayBase(this); }
    void Append(const LOADER_IgnoreData &item) { Append__t9ApeTArray1Z17LOADER_IgnoreDataRC17LOADER_IgnoreData(this, &item); }
};

extern IgnoreDataFile s_pIgnoreDataFiles[33];
extern LoaderArray *s_pIgnoreShrubData;
extern LoaderArray *s_pIgnoreTieData;

static inline unsigned char SelectLevelDef(LevelDefMap *map, const unsigned int &key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, &key, &map->current);

    if (index < 0) {
        return 0;
    }
    map->current = index;
    return 1;
}

static inline ApeLevelDef *GetLevelDef(LevelDefMap *map, const unsigned int &key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiRi(map, &key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

static inline ApeLevelDef *FindLevelDef(const char *name)
{
    unsigned int key = GenerateHash32__7ApeHashPCc(name);

    if (SelectLevelDef(&_11ApeLevelDef$s_levelDef, key)) {
        return GetLevelDef(&_11ApeLevelDef$s_levelDef, key);
    }
    return 0;
}

extern "C" void LOADER_LoadIgnoreData__FPCc(const char *levelName)
{
    char path[0x100];
    LOADER_IgnoreData data;
    int file = -1;

    data.item = 0;
    data.list = 0;
    ApeLevelDef *level = FindLevelDef(levelName);
    for (int i = 0; i < 33; i++) {
        if (s_pIgnoreDataFiles[i].level == level) {
            file = i;
            break;
        }
    }
    if (file != -1) {
        Sprintf__9ApeStringPcPCce(path, D_FE_00124F98, s_pIgnoreDataFiles[file].name);
        TiXmlDocument document(path);
        if (document.LoadFile(TIXML_ENCODING_UNKNOWN)) {
            if (s_pIgnoreShrubData != 0) {
                delete s_pIgnoreShrubData;
                s_pIgnoreShrubData = 0;
            }
            s_pIgnoreShrubData = new LoaderArray;
            TiXmlElement *root = document.FirstChildElement(D_FE_00124FA8);
            if (root != 0) {
                TiXmlElement *shrubs = root->FirstChildElement(D_FE_00124FB0);
                if (shrubs != 0) {
                    for (TiXmlElement *list = shrubs->FirstChildElement(D_FE_00124FB8); list != 0; list = list->NextSiblingElement(D_FE_00124FB8)) {
                        data.item = 0;
                        for (TiXmlElement *item = list->FirstChildElement(D_FE_00124FC8); item != 0; item = item->NextSiblingElement(D_FE_00124FC8)) {
                            unsigned char ignore;

                            QueryBoolAttribute__C12TiXmlElementPCcPbb(item, D_FE_00124FD0, &ignore, 0);
                            if (ignore) {
                                s_pIgnoreShrubData->Append(data);
                            }
                            data.item++;
                        }
                        data.list++;
                    }
                }
            }
            if (s_pIgnoreTieData != 0) {
                delete s_pIgnoreTieData;
                s_pIgnoreTieData = 0;
            }
            s_pIgnoreTieData = new LoaderArray;
            data.list = 0;
            root = document.FirstChildElement(D_FE_00124FA8);
            if (root != 0) {
                TiXmlElement *ties = root->FirstChildElement(D_FE_00124FD8);
                if (ties != 0) {
                    for (TiXmlElement *list = ties->FirstChildElement(D_FE_00124FE0); list != 0; list = list->NextSiblingElement(D_FE_00124FE0)) {
                        data.item = 0;
                        for (TiXmlElement *item = list->FirstChildElement(D_FE_00124FE8); item != 0; item = item->NextSiblingElement(D_FE_00124FE8)) {
                            unsigned char ignore;

                            QueryBoolAttribute__C12TiXmlElementPCcPbb(item, D_FE_00124FD0, &ignore, 0);
                            if (ignore) {
                                s_pIgnoreTieData->Append(data);
                            }
                            data.item++;
                        }
                        data.list++;
                    }
                }
            }
        }
    }
}
