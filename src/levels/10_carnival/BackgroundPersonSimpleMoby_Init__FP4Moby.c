/* BackgroundPersonSimpleMoby_Init__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of a simple background person group and checks its list of points,
 * then drops the model of the moby itself and stores its number as the group.
 */

typedef struct VMethod {
    short delta;                            /* 0x00 */
    short index;                            /* 0x02 */
    void (*func)();                         /* 0x04 */
} VMethod;

typedef struct ApeObj {
    char pad_00[0xC];
    const VMethod *vtbl;                    /* 0x0C */
} ApeObj;

typedef struct SubObj {
    char pad_00[0x24];
    const VMethod *vtbl;                    /* 0x24 */
} SubObj;

typedef struct Sub {
    SubObj *object;                         /* 0x00 */
} Sub;

typedef struct Curve {
    char pad_00[0x16];
    unsigned char kind;                     /* 0x16 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                           /* 0x00 */
} CurveLink;

typedef struct TriggerLink {
    int trigger;                            /* 0x00 */
} TriggerLink;

typedef struct PersonParams {
    CurveLink points;                       /* 0x00 */
    TriggerLink createTrigger;              /* 0x04 */
    TriggerLink clearTrigger;               /* 0x08 */
} PersonParams;

struct Moby;

typedef struct MobyType {
    char pad_00[0xC];
    struct Moby *mobys;                     /* 0x0C */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char group;                    /* 0x46 */
    char pad_47[1];
    Sub *sub;                               /* 0x48 */
    ApeObj *object;                         /* 0x4C */
    char pad_50[4];
    PersonParams *params;                   /* 0x54 */
    char pad_58[0x28];
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);
extern void BackgroundPersonSimple_Reset__Fv(void);
extern void _Free__6ApeMemPv10ApeMemPool(void *object, int pool);

/* Frees what a moby would need to be drawn. */
static __inline__ void FreeModel(Moby *moby)
{
    if (moby->object != 0) {
        moby->object->vtbl[2].func((char *)moby->object + moby->object->vtbl[2].delta);
        moby->object = 0;
    }
    if (moby->sub != 0) {
        if (moby->sub->object != 0) {
            moby->sub->object->vtbl[2].func((char *)moby->sub->object + moby->sub->object->vtbl[2].delta, 3);
            moby->sub->object = 0;
        }
        _Free__6ApeMemPv10ApeMemPool(moby->sub, 0);
        moby->sub = 0;
    }
}

int BackgroundPersonSimpleMoby_Init__FP4Moby(Moby *moby)
{
    PersonParams *params = moby->params;

    if (!MOBY_InitCurveLink__FP9CurveLink(&params->points)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->createTrigger)) {
        return 0;
    }
    if (!MOBY_InitTriggerLink__FP11TriggerLink(&params->clearTrigger)) {
        return 0;
    }
    if (params->points.curve->kind != 2) {
        return 0;
    }
    BackgroundPersonSimple_Reset__Fv();
    FreeModel(moby);
    moby->mode = 0;
    moby->group = moby - moby->type->mobys;
    return 1;
}
