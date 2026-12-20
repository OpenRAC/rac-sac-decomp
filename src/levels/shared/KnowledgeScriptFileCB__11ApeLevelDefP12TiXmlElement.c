/* KnowledgeScriptFileCB__11ApeLevelDefP12TiXmlElement -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the file attribute of the XML element into a copy of the string and
 * appends the copy to the knowledge script list of the most recently loaded level
 * definition. Returns 1, or 0 when no level definition is loaded.
 */

typedef struct TiXmlElement TiXmlElement;
typedef struct ApeLevelDef ApeLevelDef;
typedef struct ApeStringArray {
    char pad_00[0x14];
} ApeStringArray;

struct ApeLevelDef {
    char pad_00[0xF8];
    ApeStringArray knowledgeScripts;    /* 0xF8 */
};

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* The XML attribute name of the retail module; it has no exported name. */
extern char D_FE_00111B70[];

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *element,
                                                 const char *name);
extern unsigned int Strlen__9ApeStringPCc(const char *s);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern int Append__t9ApeTArray1ZPcRCPc(void *self, char *const *value);

int KnowledgeScriptFileCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *element)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;

    if (!def) {
        return 0;
    }

    {
        const char *path = Attribute__C12TiXmlElementPCc(element, D_FE_00111B70);
        char *copy;

        copy = _Alloc__6ApeMemUi10ApeMemPooli(Strlen__9ApeStringPCc(path) + 1, 0, 16);
        Strcpy__9ApeStringPcPCc(copy, path);
        Append__t9ApeTArray1ZPcRCPc(&def->knowledgeScripts, &copy);
    }

    return 1;
}
