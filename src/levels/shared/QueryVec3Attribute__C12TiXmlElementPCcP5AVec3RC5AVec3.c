/* QueryVec3Attribute__C12TiXmlElementPCcP5AVec3RC5AVec3 -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a vector attribute of a binary element, stored as text or as three
 * floats. Returns 0 when it was read; otherwise the default is given, with 1
 * for a missing attribute and 2 for one of another kind. The block that
 * returns 2 is there twice, and the text form is accepted only when two values
 * were read although three are asked for; the retail code does both as well.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));

typedef union AVec3 {
    u128 q;
    struct { float x, y, z; } f;
} AVec3;

typedef struct TiXmlElement {
    char pad_00[0x1C];
    int flags;                      /* 0x1C */
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);
extern int sscanf(const char *text, const char *format, ...);
extern const char D_FE_00112828[];

static __inline__ u128 MakeVec(float x, float y, float z)
{
    AVec3 out;

    out.f.x = x;
    out.f.y = y;
    out.f.z = z;
    return out.q;
}

int QueryVec3Attribute__C12TiXmlElementPCcP5AVec3RC5AVec3(const TiXmlElement *self, const char *name, AVec3 *out, const AVec3 *def)
{
    if (self->flags & 1) {
        int type;
        const void *attribute = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);

        if (attribute) {
            switch (type) {
            case 0: {
                float x, y, z;

                if (sscanf((const char *)attribute, D_FE_00112828, &x, &y, &z) == 2) {
                    out->q = MakeVec(x, y, z);
                    return 0;
                }
                out->q = def->q;
                return 2;
            }
            case 4: {
                const float *v = (const float *)attribute;

                out->q = MakeVec(v[0], v[1], v[2]);
                return 0;
            }
            default:
                out->q = def->q;
                return 2;
            }
        }
    }
    out->q = def->q;
    return 1;
}
