/* QueryBoolAttribute__C12TiXmlElementPCcPbb -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a boolean attribute of an element. Text counts as true or false by its first letter
 * after the white space, and a number by being other than zero. Returns 1 when there is no
 * such attribute and 2 when it is neither.
 */

typedef struct TiXmlElement {
    char pad0[0x1C];
    int flags;
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);

int QueryBoolAttribute__C12TiXmlElementPCcPbb(const TiXmlElement *self, const char *name, unsigned char *out, int def)
{
    int type;
    const void *attribute;
    const char *text;

    if (self->flags & 1) {
        attribute = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);
        if (attribute) {
            switch (type) {
            case 0:
                text = (const char *)attribute;
                while (*text == ' ' || (*text >= '\t' && *text <= '\r'))
                    text++;
                switch (*text) {
                case '1':
                case 'T':
                case 'Y':
                case 't':
                case 'y':
                    *out = 1;
                    return 0;
                case '0':
                case 'F':
                case 'N':
                case 'f':
                case 'n':
                    *out = 0;
                    return 0;
                }
                break;
            case 1:
                *out = *(const int *)attribute != 0;
                return 0;
            }
            *out = def;
            return 2;
        }
    }
    *out = def;
    return 1;
}
