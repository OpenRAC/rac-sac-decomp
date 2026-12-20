/* BloomCB__11ApeLevelDefP12TiXmlElement -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML element callback for the bloom settings: when a level definition is
 * active, reads the enable flag, the strength and the colour attributes of
 * the element into it and reports success.
 */

struct TiXmlElement;

typedef struct ApeRGBA {
    unsigned char rgba[4];
} ApeRGBA;

typedef struct ApeLevelDef {
    char pad_000[0x204];        /* 0x000 */
    unsigned char bloomEnabled; /* 0x204 */
    unsigned char bloomFlag;    /* 0x205 */
    char pad_206[0x02];         /* 0x206 */
    float bloomStrength;        /* 0x208 */
    ApeRGBA bloomColour;        /* 0x20C */
} ApeLevelDef;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern const char D_FE_00111C28[];
extern const char D_FE_00111C40[];
extern const char D_FE_00111C50[];
extern ApeRGBA _12ApeRGBAConst$WHITE;

extern int QueryBoolAttribute__C12TiXmlElementPCcPbb(const struct TiXmlElement *self, const char *name, unsigned char *out, int def);
extern int QueryFloatAttribute__C12TiXmlElementPCcPff(const struct TiXmlElement *self, const char *name, float *out, float def);
extern int QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA(const struct TiXmlElement *self, const char *name, ApeRGBA *out, const ApeRGBA *def);

int BloomCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;

    if (def == 0) {
        return 0;
    }
    QueryBoolAttribute__C12TiXmlElementPCcPbb(element, D_FE_00111C28, &def->bloomFlag, 0);
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111C40, &def->bloomStrength, 0.0f);
    QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA(element, D_FE_00111C50, &def->bloomColour, &_12ApeRGBAConst$WHITE);
    def->bloomEnabled = 1;
    return 1;
}
