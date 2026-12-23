/* QueryShortAttribute__C12TiXmlElementPCcPss -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a short attribute of an element, from text, an integer or a float. Returns 1 with
 * the default when there is no such attribute and 2 when it cannot be read.
 */

typedef struct TiXmlElement {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);
extern int sscanf(const char *text, const char *format, ...);
extern const char D_FE_00112808[];

int QueryShortAttribute__C12TiXmlElementPCcPss(const TiXmlElement *self, const char *name, short *out, short def)
{
    int type;
    const void *attribute;

    if (self->flags & 1) {
        attribute = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);
        if (attribute) {
            switch (type) {
            case 0: {
                int value;

                if (sscanf(attribute, D_FE_00112808, &value) != 1) {
                    *out = def;
                    return 2;
                }
                *out = value;
                return 0;
            }
            case 1:
                *out = *(const int *)attribute;
                return 0;
            case 2:
                *out = (int)*(const float *)attribute;
                return 0;
            default:
                *out = def;
                return 2;
            }
        }
    }
    *out = def;
    return 1;
}
