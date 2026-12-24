/* QueryVec2Attribute__C12TiXmlElementPCcP5AVec2RC5AVec2 -- 228 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads a two-component vector attribute of an element: text of the form {x,y}
 * is parsed, a stored vector is copied. Returns 0, or writes the default and
 * returns 1 when the attribute is missing and 2 when it is no vector. The
 * temporary vector is stored but never read back, and the block that returns 2
 * is there twice; the retail code does both as well.
 *
 * Adapted from rac-sac-decomp src/levels/shared/QueryFloatAttribute__C12TiXmlElementPCcPff.c.
 */

typedef struct AVec2 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
} AVec2;

typedef struct TiXmlElement {
    char pad_00[0x1C];
    int flags;                  /* 0x1C */
} TiXmlElement;

extern const void *Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(const TiXmlElement *self, const char *name, int *type);
extern int sscanf(const char *text, const char *format, ...);
extern const char D_FE_00112820[];

static __inline__ void CopyVec2(AVec2 *out, const AVec2 *v)
{
    out->x = v->x;
    out->y = v->y;
}

static __inline__ void SetVec2(AVec2 *out, float x, float y)
{
    AVec2 value;

    value.x = x;
    value.y = y;
    CopyVec2(out, &value);
}

int QueryVec2Attribute__C12TiXmlElementPCcP5AVec2RC5AVec2(const TiXmlElement *self, const char *name, AVec2 *out, const AVec2 *def)
{
    int type;
    const void *attr;

    if (self->flags & 1) {
        attr = Attribute__C12TiXmlElementPCcR16TiXmlBinAttrType(self, name, &type);
        if (attr) {
            switch (type) {
            case 0: {
                float x;
                float y;

                if (sscanf((const char *)attr, D_FE_00112820, &x, &y) == 2) {
                    SetVec2(out, x, y);
                    return 0;
                }
                CopyVec2(out, def);
                return 2;
            }
            case 3:
                SetVec2(out, ((const float *)attr)[0], ((const float *)attr)[1]);
                return 0;
            default:
                CopyVec2(out, def);
                return 2;
            }
        }
    }
    CopyVec2(out, def);
    return 1;
}
