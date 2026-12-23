/* AnimFileCB__11ApeLevelDefP12TiXmlElement -- 212 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback: when a level definition is current, appends a copy of the file
 * name and the hash of the library it belongs to to the level's animation lists.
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
    char pad_00[0xD0];
    struct ApeArray animFiles;              /* 0xD0 */
    struct ApeArray animLibraries;          /* 0xE4 */
} ApeLevelDef;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* "name" and "libraryid". */
extern const char D_FE_00111B70[];
extern const char D_FE_00111DD8[];

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern int QueryHashAttribute__C12TiXmlElementPCcPUiUi(const TiXmlElement *self, const char *name, unsigned int *out, unsigned int fallback);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int Append__t9ApeTArray1ZPcRCPc(struct ApeArray *self, char **item);
extern int Append__t9ApeTArray1ZUiRCUi(struct ApeArray *self, const unsigned int *value);

int AnimFileCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    const char *src;
    char *file;
    unsigned int library;

    if (def == 0) {
        return 0;
    }
    src = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    if (src == 0) {
        return 0;
    }
    file = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(src) + 1, 0, 0x10);
    Strcpy__9ApeStringPcPCc(file, src);
    file[Strlen__9ApeStringPCc(src)] = 0;
    Append__t9ApeTArray1ZPcRCPc(&def->animFiles, &file);
    QueryHashAttribute__C12TiXmlElementPCcPUiUi(elem, D_FE_00111DD8, &library, 0);
    Append__t9ApeTArray1ZUiRCUi(&def->animLibraries, &library);
    return 1;
}
