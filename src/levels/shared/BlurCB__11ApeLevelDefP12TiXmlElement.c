/* BlurCB__11ApeLevelDefP12TiXmlElement -- 148 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the blur settings of the most recently loaded level definition from
 * the XML element (a bool, an int and a float) and returns 1, or 0 when no
 * level definition is loaded.
 *
 */

typedef struct TiXmlElement TiXmlElement;
typedef struct ApeLevelDef ApeLevelDef;

struct ApeLevelDef {
    char pad_00[0x238];
    unsigned char blurSet;         /* 0x238 */
    unsigned char blurUsed;        /* 0x239 */
    unsigned char blurValue;       /* 0x23A */
    char pad_23B[1];
    float blurRadius;              /* 0x23C */
};

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;

/* The XML attribute names of the retail module; they have no exported name. */
extern char D_FE_00111C28[];
extern char D_FE_00111C40[];
extern char D_FE_00111C78[];

extern int QueryBoolAttribute__C12TiXmlElementPCcPbb(const TiXmlElement *element,
                                                       const char *name,
                                                       unsigned char *value,
                                                       unsigned char fallback);
extern int QueryIntAttribute__C12TiXmlElementPCcPii(const TiXmlElement *element,
                                                     const char *name,
                                                     int *value, int fallback);
extern int QueryFloatAttribute__C12TiXmlElementPCcPff(const TiXmlElement *element,
                                                       const char *name,
                                                       float *value, float fallback);

int BlurCB__11ApeLevelDefP12TiXmlElement(TiXmlElement *element)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    int value;

    if (!def) {
        return 0;
    }

    QueryBoolAttribute__C12TiXmlElementPCcPbb(element, D_FE_00111C28,
                                               &def->blurUsed, 0);
    QueryIntAttribute__C12TiXmlElementPCcPii(element, D_FE_00111C78,
                                             &value, 0);
    def->blurValue = (unsigned char)value;
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111C40,
                                               &def->blurRadius, 0.0f);
    def->blurSet = 1;
    return 1;
}
