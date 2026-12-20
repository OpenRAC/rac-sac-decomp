/* LevelSettingNameCB__11ApeLevelDefP12TiXmlElement -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback for the level setting name: when a level definition is being
 * loaded, copies the element's named attribute into the definition's setting
 * name field (up to 0x80 bytes) and reports success.
 */

typedef struct TiXmlElement TiXmlElement;

extern char D_FE_00111B70[];
extern void *_11ApeLevelDef$s_lastLevelDef;

extern const char *Attribute__C12TiXmlElementPCc(const TiXmlElement *self, const char *name);
extern char *Strncpy__9ApeStringPcPCci(char *dst, const char *src, int n);

int LevelSettingNameCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *e)
{
    char *def = _11ApeLevelDef$s_lastLevelDef;

    if (def == 0) {
        return 0;
    }
    Strncpy__9ApeStringPcPCci(def + 0x274, Attribute__C12TiXmlElementPCc(e, D_FE_00111B70), 0x80);
    return 1;
}
