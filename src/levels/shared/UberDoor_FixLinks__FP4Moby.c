/* UberDoor_FixLinks__FP4Moby -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resolves the links of the door's parameters and moves the door to the first
 * point of its bounding curve.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyLink {
    struct Moby *moby;              /* 0x00 */
} MobyLink;

typedef struct TriggerLink {
    struct Trigger *trigger;        /* 0x00 */
} TriggerLink;

typedef struct Curve {
    int unk_00;                     /* 0x00 */
    VEC4 *points;                   /* 0x04 */
} Curve;

typedef struct CurveLink {
    Curve *curve;                   /* 0x00 */
} CurveLink;

typedef struct UberDoorParams {
    CurveLink bounds;               /* 0x00 */
    int unk_04;                     /* 0x04 */
    TriggerLink trigger_08;         /* 0x08 */
    int unk_0C;                     /* 0x0C */
    TriggerLink lockTrigger;        /* 0x10 */
    MobyLink lockMoby;              /* 0x14 */
    MobyLink unlockMoby;            /* 0x18 */
    TriggerLink unlockTrigger;      /* 0x1C */
    TriggerLink trigger_20;         /* 0x20 */
    MobyLink moby_24;               /* 0x24 */
    TriggerLink openTrigger;        /* 0x28 */
    int unk_2C;                     /* 0x2C */
    unsigned char lockOnce;         /* 0x30 */
    unsigned char unlockOnce;       /* 0x31 */
    unsigned char needsKeycards;    /* 0x32 */
    char pad_33;
    MobyLink switchMoby;            /* 0x34 */
    MobyLink widget;                /* 0x38 */
} UberDoorParams;

typedef struct MobyForm {
    char pad_00[0x20];
    int mesh;                       /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    UberDoorParams *params;         /* 0x54 */
    struct UberDoorState *state;    /* 0x58 */
    unsigned int door;              /* 0x5C */
    int unk_60;                     /* 0x60 */
    unsigned int flags;             /* 0x64 */
} Moby;

extern unsigned int MOBY_InitCurveLink__FP9CurveLink(CurveLink *link);
extern unsigned int MOBY_InitMobyLink__FP8MobyLinkb(MobyLink *link, int allow_missing);
extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(TriggerLink *link);

static __inline__ void CopyPoint(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void UberDoor_FixLinks__FP4Moby(Moby *self)
{
    UberDoorParams *params = self->params;
    Curve *curve;

    MOBY_InitCurveLink__FP9CurveLink(&params->bounds);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->lockMoby, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->unlockMoby, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->moby_24, 0);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_08);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->lockTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->unlockTrigger);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->trigger_20);
    MOBY_InitTriggerLink__FP11TriggerLink(&params->openTrigger);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->switchMoby, 0);
    MOBY_InitMobyLink__FP8MobyLinkb(&params->widget, 0);

    curve = params->bounds.curve;
    if (curve != 0)
        CopyPoint(&self->pos, curve->points);
}
