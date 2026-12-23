/* IncludeCB__11ApeLevelDefP12TiXmlElement -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback: loads the level file named by an include element and restores the
 * loader's current file, tag and level definition afterwards.
 */

typedef struct TiXmlElement TiXmlElement;
typedef struct ApeLevelDef ApeLevelDef;

extern char _11ApeLevelDef$s_lastFileName[];
extern void *_11ApeLevelDef$s_lastXMLTagLoader;
extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* "fileName" and the warning about its absence. */
extern const char D_FE_00111AF0[];
extern const char D_FE_00111B38[];

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern char *Strcpy__9ApeStringPcPCc(char *dst, const char *src);
extern int LoadLevelsXML__11ApeLevelDefPCc(const char *path);

int IncludeCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *elem)
{
    char savedFileName[0x80];
    char path[0x80];
    void *savedTagLoader;
    ApeLevelDef *savedLevelDef;
    int result;
    const char *fileName = Attribute__C12TiXmlElementPCc(elem, D_FE_00111AF0);

    if (fileName != 0) {
        savedTagLoader = _11ApeLevelDef$s_lastXMLTagLoader;
        savedLevelDef = _11ApeLevelDef$s_lastLevelDef;
        Strcpy__9ApeStringPcPCc(savedFileName, _11ApeLevelDef$s_lastFileName);
        Strcpy__9ApeStringPcPCc(path, fileName);
        result = LoadLevelsXML__11ApeLevelDefPCc(path);
        _11ApeLevelDef$s_lastXMLTagLoader = savedTagLoader;
        _11ApeLevelDef$s_lastLevelDef = savedLevelDef;
        Strcpy__9ApeStringPcPCc(_11ApeLevelDef$s_lastFileName, savedFileName);
        return result;
    }
    Warn__6ApeLogPCce(D_FE_00111B38);
    return 0;
}
