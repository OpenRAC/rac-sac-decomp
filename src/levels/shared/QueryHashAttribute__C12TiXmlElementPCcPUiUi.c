/* QueryHashAttribute__C12TiXmlElementPCcPUiUi -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads an attribute of an element as a hash: text is hashed and a stored hash is taken as
 * it is. An integer is taken too, with a warning.
 */

typedef struct TiXmlElement {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);
extern void Warn__6ApeLogPCce(const char *format, ...);
extern const char D_FE_001128B0[];

int QueryHashAttribute__C12TiXmlElementPCcPUiUi(const TiXmlElement *self, const char *name, unsigned int *out, unsigned int def)
{
    int type;
    const void *attribute;

    if (self->flags & 1) {
        attribute = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);
        if (attribute) {
            switch (type) {
            case 0:
                *out = GenerateHash32__7ApeHashPCc(attribute);
                return 0;
            case 1:
                Warn__6ApeLogPCce(D_FE_001128B0, *(const int *)attribute, name);
                *out = *(const unsigned int *)attribute;
                return 0;
            case 6:
                *out = *(const unsigned int *)attribute;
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
