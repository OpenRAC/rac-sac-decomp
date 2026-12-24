/* VehicleObstacle_GetTargetPos__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Works out the point to aim at: the obstacle's origin moved by the two offsets of its
 * current form.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Trigger {
    int unk_00;                     /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
    unsigned int door;              /* 0x84 */
    unsigned char shape;            /* 0x88 */
} Trigger;

/* One row of the table that describes the kinds of obstacle. */
typedef struct ObstacleConfig {
    unsigned int id;                /* 0x00 */
    int reaction;                   /* 0x04 */
    unsigned char shape;            /* 0x08 */
    VEC3 offset;                    /* 0x0C */
    VEC3 bodySize;                  /* 0x18 */
    VEC3 innerSize;                 /* 0x24 */
    VEC3 reactionSize;              /* 0x30 */
    int unk_3C;                     /* 0x3C */
} ObstacleConfig;

typedef struct ObstacleAxis {
    VEC2 direction;                 /* 0x00 */
    float length;                   /* 0x08 */
} ObstacleAxis;

/* The obstacle's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct ObstacleState {
    VEC3 origin;                    /* 0x00 */
    ObstacleConfig *config;         /* 0x0C */
    Trigger body;                   /* 0x10 */
    Trigger inner;                  /* 0x9C */
    Trigger reaction;               /* 0x128 */
    WorldGridIntersectResult link;  /* 0x1B4 */
    VEC2 forward;                   /* 0x1BC */
    ObstacleAxis side;              /* 0x1C4 */
    ObstacleAxis front;             /* 0x1D0 */
    VEC3 targetPos;                 /* 0x1DC */
} ObstacleState;

typedef struct MobyForm {
    char pad_00[0x28];
    float targetHeight;             /* 0x28 */
    float targetDepth;              /* 0x2C */
    char pad_30[4];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ObstacleState *state;           /* 0x58 */
} Moby;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

VEC3 *VehicleObstacle_GetTargetPos__FP4Moby(Moby *self)
{
    ObstacleState *state = self->state;

    CopyVec3(&state->targetPos, &state->origin);
    state->targetPos.y += self->type->forms[self->form].targetHeight;
    state->targetPos.z -= self->type->forms[self->form].targetDepth;
    return &state->targetPos;
}
