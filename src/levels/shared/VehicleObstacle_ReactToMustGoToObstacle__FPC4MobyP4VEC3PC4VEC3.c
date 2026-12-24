/* VehicleObstacle_ReactToMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a position inside the body trigger is still heading for the middle or lies
 * within the depth of the inner trigger.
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

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ObstacleState *state;           /* 0x58 */
} Moby;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

static __inline__ int IsAhead(const VEC2 *delta, const VEC3 *direction)
{
    return delta->x * direction->x + delta->y * direction->z > 0.0f;
}

int VehicleObstacle_ReactToMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *self, VEC3 *pos,
                                                                   const VEC3 *direction)
{
    ObstacleState *state = self->state;
    VEC2 delta;
    int reached;

    if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(&state->body, pos))
        return 0;
    delta.x = state->body.localToWorld.row[3].x - pos->x;
    delta.y = state->body.localToWorld.row[3].z - pos->z;
    reached = IsAhead(&delta, direction);
    if (!reached)
        reached = __builtin_fabsf(delta.x * state->front.direction.x
                                  + delta.y * state->front.direction.y) < state->front.length;
    return reached;
}
