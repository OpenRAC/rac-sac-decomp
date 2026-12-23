/* GeomTemplateCB__11ApeLevelDefP12TiXmlElement -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback for a geometry template: creates an object template from the
 * element's name and base object, appends it to the level's template list and
 * fills its texture swap map from the child elements.
 */

typedef struct TiXmlElement {
    int unk_00;
    char node[0x20];                /* 0x04: TiXmlNode part */
} TiXmlElement;

struct ApeArray {
    void **items;                   /* 0x00 */
    unsigned short count;           /* 0x04 */
    unsigned short capacity;        /* 0x06 */
    char pad_08[0xC];
};

typedef struct ApeLevelDef {
    char pad_00[0x260];
    struct ApeArray objectTemplates;    /* 0x260 */
} ApeLevelDef;

typedef struct ApeBinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    unsigned short itemSize;        /* 0x04 */
    int field_08;                   /* 0x08 */
    const void *vtable;             /* 0x0C */
    void *items;                    /* 0x10 */
    int flags;                      /* 0x14 */
    int field_18;                   /* 0x18 */
    int cursor;                     /* 0x1C */
} ApeBinMap;

typedef struct ApeLevelObjectTemplate {
    char name[0x64];                /* 0x00 */
    unsigned int nameHash;          /* 0x64 */
    unsigned int baseHash;          /* 0x68 */
    ApeBinMap textureSwaps;         /* 0x6C */
} ApeLevelObjectTemplate;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern const char D_FE_00111B70[];
extern const char D_FE_00111D28[];
extern const char D_FE_00111D30[];
extern const char D_FE_00111D90[];
extern const char D_FE_00111DA0[];
extern const char D_FE_00111DB0[];

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern TiXmlElement *FirstChildElement__C9TiXmlNode(const void *node);
extern TiXmlElement *NextSiblingElement__C9TiXmlNode(const void *node);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern void Register__13ApeTBinMapMgrP14ApeTBinMapBase(ApeBinMap *map);
extern int Append__t9ApeTArray1ZP22ApeLevelObjectTemplateRCP22ApeLevelObjectTemplate(struct ApeArray *self, ApeLevelObjectTemplate **item);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern void Add__t10ApeTBinMap2ZUiZUiRCUiUi(ApeBinMap *map, const unsigned int *key, unsigned int value);

static __inline__ void ConstructBinMap(ApeBinMap *map)
{
    map->count = 0;
    map->flags &= ~1;
    map->itemSize = 8;
    map->vtable = D_FE_00111D30;
    map->capacity = 0;
    map->field_08 = 0;
    map->items = 0;
    map->field_18 = 0;
    Register__13ApeTBinMapMgrP14ApeTBinMapBase(map);
    map->cursor = 0;
}

static __inline__ ApeLevelObjectTemplate *ConstructTemplate(ApeLevelObjectTemplate *self)
{
    ConstructBinMap(&self->textureSwaps);
    return self;
}

int GeomTemplateCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    const char *name;
    const char *baseName;
    ApeLevelObjectTemplate *object;
    TiXmlElement *child;

    if (def == 0) {
        return 0;
    }
    name = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    baseName = Attribute__C12TiXmlElementPCc(elem, D_FE_00111D28);
    if (name == 0 || baseName == 0) {
        return 0;
    }
    object = ConstructTemplate(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeLevelObjectTemplate), 0, 0x10));
    Append__t9ApeTArray1ZP22ApeLevelObjectTemplateRCP22ApeLevelObjectTemplate(&def->objectTemplates, &object);
    object->nameHash = GenerateHash32__7ApeHashPCc(name);
    object->baseHash = GenerateHash32__7ApeHashPCc(baseName);
    Strncpy__9ApeStringPcPCci(object->name, name, sizeof(object->name) - 1);
    object->name[sizeof(object->name) - 1] = 0;

    child = FirstChildElement__C9TiXmlNode(elem->node);
    while (child != 0) {
        const void *node = child->node;

        if (GenerateHash32__7ApeHashPCc(D_FE_00111D90)) {
            const char *oldTexture = Attribute__C12TiXmlElementPCc(child, D_FE_00111DA0);
            const char *newTexture = Attribute__C12TiXmlElementPCc(child, D_FE_00111DB0);
            unsigned int oldHash = GenerateHash32__7ApeHashPCc(oldTexture);
            unsigned int newHash = GenerateHash32__7ApeHashPCc(newTexture);

            Add__t10ApeTBinMap2ZUiZUiRCUiUi(&object->textureSwaps, &oldHash, newHash);
        }
        child = NextSiblingElement__C9TiXmlNode(node);
    }
    return 1;
}
