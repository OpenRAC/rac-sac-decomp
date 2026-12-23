/* ParseLevel__11ApeLevelDefP12TiXmlElement -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks an element and its siblings, calls the loader registered for each tag and goes
 * into the children when the loader asks for it.  Returns 0 as soon as a loader fails.
 */

struct TiXmlElement;

typedef int (*ApeXMLFunc)(struct TiXmlElement *element);

typedef struct TiXmlNode {
    char pad_00[0x14];
    unsigned int hash;                  /* 0x14 */
    unsigned int flags;                 /* 0x18 */
} TiXmlNode;

typedef struct TiXmlElement {
    int field_00;                       /* 0x00 */
    TiXmlNode node;                     /* 0x04 */
} TiXmlElement;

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
    unsigned int flags;                 /* 0x14 */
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

typedef struct LoaderRef {
    ApeLevelDefXMLLoader *loader;       /* 0x00 */
} LoaderRef;

extern LoaderRef _11ApeLevelDef$s_lastXMLTagLoader;

extern int FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi(LoaderMap *map, const unsigned int *key, int *index);

extern TiXmlElement *FirstChildElement__C9TiXmlNode(const TiXmlNode *node);
extern TiXmlElement *NextSiblingElement__C9TiXmlNode(const TiXmlNode *node);
extern int ParseLevel__11ApeLevelDefP12TiXmlElement(TiXmlElement *element);

static __inline__ TiXmlElement *GetNext(const TiXmlElement *element)
{
    return NextSiblingElement__C9TiXmlNode(&element->node);
}

static __inline__ void GetHash(const TiXmlNode *node, unsigned int *hash)
{
    if (node->flags & 1) {
        *hash = node->hash;
    } else {
        *hash = 0;
    }
}

static __inline__ ApeLevelDefXMLLoader *FindLoader(LoaderMap *map, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP20ApeLevelDefXMLLoaderRCUiRi(map, key, &map->current);

    if (index == -1) {
        return 0;
    }
    map->current = index;
    return map->items[index].value;
}

int ParseLevel__11ApeLevelDefP12TiXmlElement(TiXmlElement *element)
{
    ApeLevelDefXMLLoader *parent = _11ApeLevelDef$s_lastXMLTagLoader.loader;
    int ok = 1;

    while (ok && element != 0) {
        unsigned int key;

        _11ApeLevelDef$s_lastXMLTagLoader.loader = parent;
        GetHash(&element->node, &key);
        if (_11ApeLevelDef$s_lastXMLTagLoader.loader == 0) {
            if (FindLoader(&_11ApeLevelDef$s_xmlHandler, &key) == 0) {
                _11ApeLevelDef$s_lastXMLTagLoader.loader = 0;
            } else {
                _11ApeLevelDef$s_lastXMLTagLoader.loader = FindLoader(&_11ApeLevelDef$s_xmlHandler, &key);
            }
        } else {
            if (FindLoader(&parent->children, &key) == 0) {
                _11ApeLevelDef$s_lastXMLTagLoader.loader = 0;
            } else {
                _11ApeLevelDef$s_lastXMLTagLoader.loader = FindLoader(&parent->children, &key);
            }
        }
        if (_11ApeLevelDef$s_lastXMLTagLoader.loader != 0) {
            ok = _11ApeLevelDef$s_lastXMLTagLoader.loader->func(element);
            if (ok && _11ApeLevelDef$s_lastXMLTagLoader.loader->parseChildren) {
                ok = ParseLevel__11ApeLevelDefP12TiXmlElement(FirstChildElement__C9TiXmlNode(&element->node));
            }
        }
        element = GetNext(element);
    }
    _11ApeLevelDef$s_lastXMLTagLoader.loader = parent;
    return ok;
}
