/* LevelCB__11ApeLevelDefP12TiXmlElement -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback: creates a level definition, registers it under the hash of its
 * name and records the level it includes, if any.
 */

typedef struct TiXmlElement TiXmlElement;

struct ApeArray {
    void *items;                            /* 0x00 */
    unsigned short count;                   /* 0x04 */
    unsigned short capacity;                /* 0x06 */
    void *allocator;                        /* 0x08 */
    short itemSize;                         /* 0x0C */
    int flags;                              /* 0x10 */
};

typedef struct ApeLevelDef {
    char name[0x80];                        /* 0x000 */
    struct ApeArray includes;               /* 0x080 */
    char pad_094[0x30C];
} ApeLevelDef;

typedef struct LevelDefMap LevelDefMap;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern LevelDefMap _11ApeLevelDef$s_levelDef;

/* "name" and "include". */
extern const char D_FE_00111B70[];
extern const char D_FE_00111B78[];

extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern ApeLevelDef *__11ApeLevelDef(ApeLevelDef *self);
extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);
extern void Add__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiP11ApeLevelDef(LevelDefMap *self, const unsigned int *key, ApeLevelDef *value);
extern int Append__t9ApeTArray1ZUiRCUi(struct ApeArray *self, const unsigned int *value);

int LevelCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    const char *name;
    const char *include;

    _11ApeLevelDef$s_lastLevelDef = __11ApeLevelDef(_Alloc__6ApeMemUi10ApeMemPooli(sizeof(ApeLevelDef), 0, 16));
    name = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    if (name != 0) {
        unsigned int key = GenerateHash32__7ApeHashPCc(name);

        Strncpy__9ApeStringPcPCci(_11ApeLevelDef$s_lastLevelDef->name, name, sizeof(_11ApeLevelDef$s_lastLevelDef->name));
        Add__t10ApeTBinMap2ZUiZP11ApeLevelDefRCUiP11ApeLevelDef(&_11ApeLevelDef$s_levelDef, &key, _11ApeLevelDef$s_lastLevelDef);
    }
    include = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B78);
    if (include != 0) {
        unsigned int includeKey = GenerateHash32__7ApeHashPCc(include);

        Append__t9ApeTArray1ZUiRCUi(&_11ApeLevelDef$s_lastLevelDef->includes, &includeKey);
    }
    return 1;
}
