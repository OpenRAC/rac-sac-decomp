/* CombinedSanCB__11ApeLevelDefP12TiXmlElement -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback for a combined scene file: adds the cooked version of the named
 * file to the level's scene list when it exists, else the file itself; when
 * neither exists, parses the element's children with the parent tag loader.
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
    char pad_00[0xA8];
    struct ApeArray sceneFiles;     /* 0xA8 */
} ApeLevelDef;

typedef struct ApeLevelDefXMLLoader {
    char pad_00[0x2C];
    struct ApeLevelDefXMLLoader *parent;    /* 0x2C */
} ApeLevelDefXMLLoader;

typedef struct VMethod {
    short delta;
    short index;
    int (*func)(void *self);
} VMethod;

typedef struct ApeFile {
    char pad_00[0x110];
    const VMethod *vtbl;            /* 0x110 */
} ApeFile;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern ApeLevelDefXMLLoader *_11ApeLevelDef$s_lastXMLTagLoader;
extern const char D_FE_00111B70[];
extern const char D_FE_00111DC0[];
extern const char D_FE_00111DC8[];
extern const char D_FE_00111DD0[];

extern char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern TiXmlElement *FirstChildElement__C9TiXmlNode(const void *node);
extern int ParseLevel__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem);
extern int Sprintf__9ApeStringPcPCce(char *dst, const char *format, ...);
extern ApeFile *Open__7ApeFilePCcT1(const char *name, const char *mode);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int align);
extern int Append__t9ApeTArray1ZPcRCPc(struct ApeArray *self, char **item);

/* Closes an opened file through its virtual method. */
static __inline__ void CloseFile(ApeFile *file)
{
    file->vtbl[2].func((char *)file + file->vtbl[2].delta);
}

int CombinedSanCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    char cooked[0x100];
    char *name;
    char *cookedCopy;
    char *copy;
    ApeFile *file;
    ApeLevelDefXMLLoader *loader;

    if (def == 0) {
        return 0;
    }
    name = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    if (name == 0) {
        return 0;
    }
    Sprintf__9ApeStringPcPCce(cooked, D_FE_00111DC0, name, D_FE_00111DC8);
    file = Open__7ApeFilePCcT1(cooked, D_FE_00111DD0);
    if (file != 0) {
        CloseFile(file);
        cookedCopy = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(cooked) + 1, 0, 0x10);
        Strcpy__9ApeStringPcPCc(cookedCopy, cooked);
        cookedCopy[Strlen__9ApeStringPCc(cooked)] = 0;
        Append__t9ApeTArray1ZPcRCPc(&def->sceneFiles, &cookedCopy);
        return 1;
    }
    file = Open__7ApeFilePCcT1(name, D_FE_00111DD0);
    if (file != 0) {
        CloseFile(file);
        copy = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(name) + 1, 0, 0x10);
        Strcpy__9ApeStringPcPCc(copy, name);
        copy[Strlen__9ApeStringPCc(name)] = 0;
        Append__t9ApeTArray1ZPcRCPc(&def->sceneFiles, &copy);
        return 1;
    }
    loader = _11ApeLevelDef$s_lastXMLTagLoader;
    _11ApeLevelDef$s_lastXMLTagLoader = loader->parent;
    ParseLevel__11ApeLevelDefP12TiXmlElement(FirstChildElement__C9TiXmlNode(elem->node));
    _11ApeLevelDef$s_lastXMLTagLoader = loader;
    return 1;
}
