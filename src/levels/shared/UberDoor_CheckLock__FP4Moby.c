/* UberDoor_CheckLock__FP4Moby -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locks the door when one of its lock conditions holds and returns 1 when it
 * did: a trigger, a moby, a switch, a gadget bot widget or missing keycards.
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

typedef struct UberDoorState {
    char pad_00[0x34];
    unsigned char locked;           /* 0x34 */
    unsigned char lockChanged;      /* 0x35 */
} UberDoorState;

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

extern Moby *g_pActivePlayer;
extern int GLOBALVARS_IsDoorOpen__FUi(unsigned int id);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern int GadgetBotWidgetShared_IsActive__FP4Moby(Moby *widget);
extern int Keycard_AllKeycardsAcquired__Fv(void);

int UberDoor_CheckLock__FP4Moby(Moby *self)
{
    UberDoorParams *params = self->params;
    UberDoorState *state = self->state;

    if (params->openTrigger.trigger && GLOBALVARS_IsDoorOpen__FUi(self->door))
        return 0;

    if (params->lockTrigger.trigger
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->lockTrigger.trigger, &g_pActivePlayer->pos)) {
        if (params->lockOnce)
            params->lockTrigger.trigger = 0;
        state->lockChanged = 1;
        state->locked = 1;
        return 1;
    }
    if (params->lockMoby.moby && !(params->lockMoby.moby->flags & 1)) {
        if (params->lockOnce)
            params->lockMoby.moby = 0;
        state->lockChanged = 1;
        state->locked = 1;
        return 1;
    }
    if (params->switchMoby.moby && params->switchMoby.moby->mode == 1) {
        state->lockChanged = 1;
        state->locked = 1;
        return 1;
    }
    if (params->widget.moby && !GadgetBotWidgetShared_IsActive__FP4Moby(params->widget.moby)) {
        state->lockChanged = 1;
        state->locked = 1;
        return 1;
    }
    if (params->needsKeycards && !Keycard_AllKeycardsAcquired__Fv()) {
        state->lockChanged = 1;
        state->locked = 1;
        return 1;
    }
    return 0;
}
