/* RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb -- 676 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the function that loads a level definition tag.  The tag is given by its path,
 * with dots between the names; every tag above it must be registered already.
 */

struct TiXmlElement;

typedef int (*ApeXMLFunc)(struct TiXmlElement *element);

typedef struct LoaderEntry {
    unsigned int key;                   /* 0x00 */
    struct ApeLevelDefXMLLoader *value; /* 0x04 */
} LoaderEntry;

typedef struct LoaderMap {
    unsigned short count;               /* 0x00 */
    unsigned short capacity;            /* 0x02 */
    unsigned short entrySize;           /* 0x04 */
    int field_08;                       /* 0x08 */
    const void *vtable;                 /* 0x0C */
    LoaderEntry *items;                 /* 0x10 */
    int flags;                          /* 0x14 */
    int field_18;                       /* 0x18 */
    int current;                        /* 0x1C */
} LoaderMap;

typedef struct ApeLevelDefXMLLoader {
    int field_00;                       /* 0x00 */
    ApeXMLFunc func;                    /* 0x04 */
    unsigned char parseChildren;        /* 0x08 */
    LoaderMap children;                 /* 0x0C */
    struct ApeLevelDefXMLLoader *parent; /* 0x2C */
    int field_30;                       /* 0x30 */
} ApeLevelDefXMLLoader;

extern LoaderMap _11ApeLevelDef$s_xmlHandler;

typedef struct StringArray {
    char **items;                       /* 0x00 */
    unsigned short count;               /* 0x04 */
    unsigned short capacity;            /* 0x06 */
    unsigned int flags;                 /* 0x08 */
    unsigned short elementSize;         /* 0x0C */
    void *allocator;                    /* 0x10 */
} StringArray;

extern const char D_FE_00111A80[];
extern const char D_FE_00111A88[];

extern void Snprintf__9ApeStringPciPCce(char *out, int size, const char *format, ...);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern int Append__t9ApeTArray1ZPcRCPc(StringArray *self, char *const *item);
extern void Destroy__12ApeArrayBase(StringArray *self);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(LoaderMap *map);
extern void Add__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiP20ApeLevelDefXMLLoader(LoaderMap *map, const unsigned int *key, ApeLevelDefXMLLoader *value);
extern int FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi(LoaderMap *map, const unsigned int *key, int *index);

static __inline__ ApeLevelDefXMLLoader *FindLoader(LoaderMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi(map, key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

static __inline__ void InitArrayBase(StringArray *self)
{
    self->elementSize = 0;
    self->items = 0;
    self->count = 0;
    self->capacity = 0;
    self->flags = 0;
    self->allocator = 0;
}

static __inline__ void InitStringArray(StringArray *self)
{
    InitArrayBase(self);
    self->elementSize = sizeof(char *);
}

static __inline__ void DestroyStringArray(StringArray *self)
{
    Destroy__12ApeArrayBase(self);
}

static __inline__ void AddName(StringArray *names, char *name)
{
    Append__t9ApeTArray1ZPcRCPc(names, &name);
}

static __inline__ char **GetName(StringArray *names, unsigned int index)
{
    return &names->items[index];
}

static __inline__ void InitMapBase(LoaderMap *self)
{
    self->count = 0;
    self->entrySize = 8;
    self->flags &= ~1;
    self->capacity = 0;
    self->field_08 = 0;
    self->items = 0;
    self->field_18 = 0;
}

static __inline__ void InitMap(LoaderMap *self)
{
    InitMapBase(self);
    self->vtable = D_FE_00111A88;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(self);
    self->current = 0;
}

static __inline__ ApeLevelDefXMLLoader *InitLoader(ApeLevelDefXMLLoader *self, ApeXMLFunc func, int parseChildren)
{
    InitMap(&self->children);
    self->func = func;
    self->parseChildren = parseChildren;
    return self;
}

void RegisterFuncHandler__11ApeLevelDefPcPFP12TiXmlElement_bb(char *path, ApeXMLFunc func, int parseChildren)
{
    char buffer[100];
    StringArray names;
    ApeLevelDefXMLLoader *parent;
    ApeLevelDefXMLLoader *loader;
    unsigned int hash;
    unsigned int n;
    int start;
    int i;

    Snprintf__9ApeStringPciPCce(buffer, 99, D_FE_00111A80, path);
    InitStringArray(&names);
    buffer[99] = 0;
    start = 0;
    for (i = 0; i < 100 && buffer[i] != 0; i++) {
        if (buffer[i] == '.') {
            buffer[i] = 0;
            AddName(&names, &buffer[start]);
            start = i + 1;
        }
    }
    if (start != i) {
        AddName(&names, &buffer[start]);
    }
    parent = 0;
    for (n = 0; n < names.count - 1; n++) {
        unsigned int key = GenerateHash32__7ApeHashPCc(*GetName(&names, n));

        if (parent == 0) {
            parent = FindLoader(&_11ApeLevelDef$s_xmlHandler, &key);
            if (parent == 0) {
                DestroyStringArray(&names);
                return;
            }
        } else {
            parent = FindLoader(&parent->children, &key);
            if (parent == 0) {
                DestroyStringArray(&names);
                return;
            }
        }
    }
    loader = InitLoader(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeLevelDefXMLLoader), 0, 16), func, parseChildren);
    hash = GenerateHash32__7ApeHashPCc(*GetName(&names, names.count - 1));
    if (parent == 0) {
        Add__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiP20ApeLevelDefXMLLoader(&_11ApeLevelDef$s_xmlHandler, &hash, loader);
    } else {
        Add__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiP20ApeLevelDefXMLLoader(&parent->children, &hash, loader);
    }
    loader->parent = parent;
    DestroyStringArray(&names);
}
