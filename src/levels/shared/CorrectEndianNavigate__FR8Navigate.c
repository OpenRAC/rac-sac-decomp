/* CorrectEndianNavigate__FR8Navigate -- 340 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reverses the byte order of a navigator: its two points, its links, its numbers and its two pointers.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct TriggerLink {
    int trigger;                    /* 0x00 */
} TriggerLink;

typedef struct CurveLink {
    int curve;                      /* 0x00 */
} CurveLink;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

struct NavVTable;

typedef struct Navigate {
    VEC2 target;                    /* 0x00 */
    VEC2 field_08;                  /* 0x08 */
    TriggerLink trigger;            /* 0x10 */
    CurveLink curve;                /* 0x14 */
    MobyLink moby;                  /* 0x18 */
    unsigned int field_1C;          /* 0x1C */
    unsigned int field_20;          /* 0x20 */
    unsigned int field_24;          /* 0x24 */
    const struct NavVTable *vtable; /* 0x28 */
    void *userData;                 /* 0x2C */
} Navigate;

union Word32 {
    unsigned int value;
    struct {
        unsigned int b0 : 8;
        unsigned int b1 : 8;
        unsigned int b2 : 8;
        unsigned int b3 : 8;
    } bytes;
};

extern void CorrectEndianVec2__FR4VEC2(VEC2 *v);
extern void CorrectEndianTriggerLink__FR11TriggerLink(TriggerLink *link);
extern void CorrectEndianCurveLink__FR9CurveLink(CurveLink *link);
extern void CorrectEndianMobyLink__FR8MobyLink(MobyLink *link);
extern void ApeEndianSwap__H1ZC9NavVTable_RPX01_v(const struct NavVTable **p);
extern void ApeEndianSwap__H1Zv_RPX01_v(void **p);

static __inline__ void Reverse32(unsigned int *field)
{
    union Word32 w;
    unsigned char *p = (unsigned char *)field;

    w.bytes.b3 = p[0];
    w.bytes.b2 = p[1];
    w.bytes.b1 = p[2];
    w.bytes.b0 = p[3];
    *field = w.value;
}

void CorrectEndianNavigate__FR8Navigate(Navigate *nav)
{
    CorrectEndianVec2__FR4VEC2(&nav->target);
    CorrectEndianVec2__FR4VEC2(&nav->field_08);
    CorrectEndianTriggerLink__FR11TriggerLink(&nav->trigger);
    CorrectEndianCurveLink__FR9CurveLink(&nav->curve);
    CorrectEndianMobyLink__FR8MobyLink(&nav->moby);
    Reverse32(&nav->field_1C);
    Reverse32(&nav->field_20);
    Reverse32(&nav->field_24);
    ApeEndianSwap__H1ZC9NavVTable_RPX01_v(&nav->vtable);
    ApeEndianSwap__H1Zv_RPX01_v(&nav->userData);
}
