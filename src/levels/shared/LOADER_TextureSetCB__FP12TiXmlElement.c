/* LOADER_TextureSetCB__FP12TiXmlElement -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads one texture set element: the textures listed for a material are
 * added to the map, unless the material already has a set.
 */

/* One virtual method: the adjustment of the object, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct LOADER_TextureSet {
    int field_00;                   /* 0x00 */
    unsigned int textures[8];       /* 0x04 */
    const VMethod *vtable;          /* 0x24 */
} LOADER_TextureSet;

typedef struct ApeTBinMapEntry {
    unsigned int key;               /* 0x00 */
    LOADER_TextureSet *value;       /* 0x04 */
} ApeTBinMapEntry;

typedef struct ApeTBinMap {
    unsigned short count;           /* 0x00 */
    unsigned short capacity;        /* 0x02 */
    char pad_04[0x0C];              /* 0x04 */
    ApeTBinMapEntry *items;         /* 0x10 */
    int flags;                      /* 0x14 */
    int unk_18;                     /* 0x18 */
    int current;                    /* 0x1C */
} ApeTBinMap;

typedef struct TiXmlNode {
    int field_00;
} TiXmlNode;

typedef struct TiXmlElement {
    int field_00;                   /* 0x00 */
    TiXmlNode node;                 /* 0x04 */
} TiXmlElement;

extern ApeTBinMap s_pTextureSetMap;
extern const VMethod _vt$17LOADER_TextureSet[];
extern char D_FE_00124F58[];
extern char D_FE_00124F80[];
extern char D_FE_00124F90[];

extern void *BucketAlloc__6ApeMemUi(unsigned int size);
extern void *memset(void *dst, int value, unsigned int size);
extern int QueryHashAttribute__C12TiXmlElementPCcPUiUi(const TiXmlElement *self, const char *name, unsigned int *hash,
                                                       unsigned int fallback);
extern TiXmlElement *FirstChildElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);
extern TiXmlElement *NextSiblingElement__C9TiXmlNodePCc(const TiXmlNode *self, const char *name);
extern int FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(ApeTBinMap *self, const unsigned int *key,
                                                                   int *index);
extern void Add__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiP17LOADER_TextureSet(ApeTBinMap *self,
                                                                                const unsigned int *key,
                                                                                LOADER_TextureSet *value);

static __inline__ unsigned char Seek(ApeTBinMap *self, const unsigned int *key)
{
    int index = FindIndex__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiRi(self, key, &self->current);

    if (index < 0)
        return 0;
    self->current = index;
    return 1;
}

static __inline__ LOADER_TextureSet *ConstructTextureSet(LOADER_TextureSet *self)
{
    self->vtable = _vt$17LOADER_TextureSet;
    memset(self->textures, 0, 0x1C);
    return self;
}

int LOADER_TextureSetCB__FP12TiXmlElement(TiXmlElement *element)
{
    unsigned int material;
    LOADER_TextureSet *set;
    TiXmlElement *child;
    int count;

    QueryHashAttribute__C12TiXmlElementPCcPUiUi(element, D_FE_00124F80, &material, 0);
    if (Seek(&s_pTextureSetMap, &material))
        return 1;
    set = ConstructTextureSet(BucketAlloc__6ApeMemUi(sizeof(LOADER_TextureSet)));
    count = 0;
    for (child = FirstChildElement__C9TiXmlNodePCc(&element->node, D_FE_00124F90); child != 0;
         child = NextSiblingElement__C9TiXmlNodePCc(&child->node, D_FE_00124F90)) {
        QueryHashAttribute__C12TiXmlElementPCcPUiUi(child, D_FE_00124F58, &set->textures[count], 0);
        count++;
        if (count >= 8)
            break;
    }
    Add__t10ApeTBinMap2ZUiZP17LOADER_TextureSetRCUiP17LOADER_TextureSet(&s_pTextureSetMap, &material, set);
    return 1;
}
