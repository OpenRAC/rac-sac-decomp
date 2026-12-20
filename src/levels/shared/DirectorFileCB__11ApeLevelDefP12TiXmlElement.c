/* DirectorFileCB__11ApeLevelDefP12TiXmlElement -- 156 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback: when a level definition is current, copies the element's
 * attribute string into a new heap string and appends it to the level's
 * director file list.
 */

typedef struct TiXmlElement TiXmlElement;
typedef struct ApeLevelDef ApeLevelDef;

struct ApeArray {
    void **items;
    unsigned short count;
    unsigned short capacity;
};

struct ApeLevelDef {
    char pad_00[0xBC];
    struct ApeArray directorFiles;  /* 0xBC */
};

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* The XML attribute name of the retail module; it has no exported name. */
extern char D_FE_00111B70[];

extern char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, void *pool, int align);
extern int Append__t9ApeTArray1ZPcRCPc(struct ApeArray *self, char **item);

int DirectorFileCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    ApeLevelDef *def;
    char *src;
    char *buf;

    def = _11ApeLevelDef$s_lastLevelDef;
    if (def == 0) {
        return 0;
    }
    src = Attribute__C12TiXmlElementPCc(elem, D_FE_00111B70);
    if (src == 0) {
        return 0;
    }
    buf = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(src) + 1, 0, 0x10);
    Strcpy__9ApeStringPcPCc(buf, src);
    buf[Strlen__9ApeStringPCc(src)] = 0;
    Append__t9ApeTArray1ZPcRCPc(&def->directorFiles, &buf);
    return 1;
}
