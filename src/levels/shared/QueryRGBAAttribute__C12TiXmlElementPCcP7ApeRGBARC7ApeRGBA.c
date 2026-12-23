/* QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA -- 360 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a colour attribute of a binary element, stored as four bytes or as text
 * with decimal or hexadecimal numbers. Returns 0 when it was read; otherwise the
 * default is given, with 1 for a missing attribute and 2 for one of another kind.
 */

typedef struct APERGBA {
    unsigned char c[4];
} APERGBA;

typedef struct TiXmlElement {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);
extern int sscanf(const char *text, const char *format, ...);
extern void Set__7ApeRGBAUcUcUcUc(APERGBA *self, unsigned char r, unsigned char g, unsigned char b, unsigned char a);
extern const char D_FE_00112838[];
extern const char D_FE_00112848[];

static __inline__ void SetColor(APERGBA *out, unsigned char r, unsigned char g, unsigned char b, unsigned char a)
{
    APERGBA color;

    Set__7ApeRGBAUcUcUcUc(&color, r, g, b, a);
    *out = color;
}

int QueryRGBAAttribute__C12TiXmlElementPCcP7ApeRGBARC7ApeRGBA(const TiXmlElement *self, const char *name, APERGBA *out, const APERGBA *def)
{
    if (self->flags & 1) {
        int type;
        const void *attribute = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);

        if (attribute) {
            switch (type) {
            case 0: {
                unsigned int r, g, b, a;

                if (sscanf((const char *)attribute, D_FE_00112838, &r, &g, &b, &a) == 4
                    || sscanf((const char *)attribute, D_FE_00112848, &r, &g, &b, &a) == 4) {
                    SetColor(out, r, g, b, a);
                    return 0;
                }
                *out = *def;
                return 2;
            }
            case 5: {
                const unsigned char *c = (const unsigned char *)attribute;

                SetColor(out, c[0], c[1], c[2], c[3]);
                return 0;
            }
            default:
                *out = *def;
                return 2;
            }
        }
    }
    *out = *def;
    return 1;
}
