/* DesaturationCB__11ApeLevelDefP12TiXmlElement -- 412 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * XML callback for the desaturation settings: reads the enable flag, the
 * intensity, the tint, the blend mode and the filter type of the element into
 * the current level definition.
 */

struct TiXmlElement;

typedef struct ApeRGBA {
    unsigned char rgba[4];
} ApeRGBA;

typedef struct ApeLevelDef {
    char pad_000[0x219];
    unsigned char desaturationSet;      /* 0x219 */
    unsigned char desaturationEnabled;  /* 0x21A */
    char pad_21B[1];
    float desaturationIntensity;        /* 0x21C */
    ApeRGBA desaturationTint;           /* 0x220 */
    int desaturationBlendMode;          /* 0x224 */
    int desaturationType;               /* 0x228 */
} ApeLevelDef;

extern ApeLevelDef *_11ApeLevelDef$s_lastLevelDef;
extern const char D_FE_00111C28[];
extern const char D_FE_00111C40[];
extern const char D_FE_00111C88[];
extern const char D_FE_00111C90[];
extern const char D_FE_00111CA0[];
extern const char D_FE_00111CA8[];
extern const char D_FE_00111CB0[];
extern const char D_FE_00111CC0[];
extern const char D_FE_00111CD0[];
extern const char D_FE_00111CD8[];
extern const char D_FE_00111CE8[];
extern const char D_FE_00111CF8[];
extern ApeRGBA _12ApeRGBAConst$WHITE;

extern const char *Attribute__C12TiXmlElementPCc(const struct TiXmlElement *self, const char *name);
extern int Stricmp__9ApeStringPCcT1(const char *a, const char *b);
extern int QueryBoolAttribute__C12TiXmlElementPCcPbb(const struct TiXmlElement *self, const char *name, unsigned char *out, int def);
extern int QueryFloatAttribute__C12TiXmlElementPCcPff(const struct TiXmlElement *self, const char *name, float *out, float def);
extern int QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA(const struct TiXmlElement *self, const char *name, ApeRGBA *out, const ApeRGBA *def);

int DesaturationCB__11ApeLevelDefP12TiXmlElement(struct TiXmlElement *element)
{
    ApeLevelDef *def = _11ApeLevelDef$s_lastLevelDef;
    const char *text;

    if (def == 0) {
        return 0;
    }
    QueryBoolAttribute__C12TiXmlElementPCcPbb(element, D_FE_00111C28, &def->desaturationEnabled, 0);
    QueryFloatAttribute__C12TiXmlElementPCcPff(element, D_FE_00111C40, &def->desaturationIntensity, 0.0f);
    QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA(element, D_FE_00111C88, &def->desaturationTint, &_12ApeRGBAConst$WHITE);

    text = Attribute__C12TiXmlElementPCc(element, D_FE_00111C90);
    if (text != 0) {
        if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CA0) == 0) {
            def->desaturationBlendMode = 0;
        } else if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CA8) == 0) {
            def->desaturationBlendMode = 2;
        } else if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CB0) == 0) {
            def->desaturationBlendMode = 3;
        } else if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CC0) == 0) {
            def->desaturationBlendMode = 4;
        }
    } else {
        def->desaturationBlendMode = 2;
    }

    text = Attribute__C12TiXmlElementPCc(element, D_FE_00111CD0);
    if (text != 0) {
        if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CD8) == 0) {
            def->desaturationType = 0;
        } else if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CE8) == 0) {
            def->desaturationType = 1;
        } else if (Stricmp__9ApeStringPCcT1(text, D_FE_00111CF8) == 0) {
            def->desaturationType = 2;
        }
    } else {
        def->desaturationType = 0;
    }
    def->desaturationSet = 1;
    return 1;
}
