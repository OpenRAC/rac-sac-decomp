/* UberDoor_GetBound__FP4VEC3T0PC4Moby -- 796 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives the box the door sweeps: the one spanned by its bounding curve, or its
 * collision centre stretched along the door's axis by a length kept per mesh.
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

/* How far a door mesh slides along its forward axis. */
typedef struct DoorTravel {
    int mesh;                       /* 0x00 */
    float distance;                 /* 0x04 */
} DoorTravel;

extern DoorTravel D_L01_002AE598[15];
extern int MOBY_GetCollisionCenter__FP4VEC3PC4Moby(VEC3 *center, const Moby *moby);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    float x = in->x;
    float y = in->y;
    float z = in->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *base, const VEC4 *dir, float scale)
{
    out->x = base->x + dir->x * scale;
    out->y = base->y + dir->y * scale;
    out->z = base->z + dir->z * scale;
}

static __inline__ DoorTravel *FindTravel(int mesh)
{
    DoorTravel *found = 0;
    unsigned int i;

    for (i = 0; i < 15; i++) {
        found = &D_L01_002AE598[i];
        if (D_L01_002AE598[i].mesh == mesh)
            break;
    }
    return found;
}

int UberDoor_GetBound__FP4VEC3T0PC4Moby(VEC3 *min, VEC3 *max, const Moby *self)
{
    UberDoorParams *params = self->params;
    VEC3 center;

    if (!MOBY_GetCollisionCenter__FP4VEC3PC4Moby(&center, self))
        return 0;

    Copy(min, &center);
    Copy(max, &center);
    if (params->bounds.curve) {
        const VEC4 *start = &params->bounds.curve->points[0];
        const VEC4 *end = &params->bounds.curve->points[1];
        VEC3 offset;

        if (start->x > end->x) {
            max->x = start->x + 0.1f;
            min->x = end->x - 0.1f;
        } else {
            max->x = end->x + 0.1f;
            min->x = start->x - 0.1f;
        }
        if (start->y > end->y) {
            max->y = start->y + 0.1f;
            min->y = end->y - 0.1f;
        } else {
            max->y = end->y + 0.1f;
            min->y = start->y - 0.1f;
        }
        if (start->z > end->z) {
            max->z = start->z + 0.1f;
            min->z = end->z - 0.1f;
        } else {
            max->z = end->z + 0.1f;
            min->z = start->z - 0.1f;
        }
        Subtract(&offset, &center, &self->pos);
        Add(max, max, &offset);
        Add(min, min, &offset);
    } else {
        DoorTravel *travel = FindTravel(self->type->forms[self->form].mesh);

        if (!travel)
            return 0;
        if (travel->distance > 0.0f)
            AddScaled(max, &center, &self->forward, travel->distance);
        else
            AddScaled(min, &center, &self->forward, travel->distance);
    }
    return 1;
}
