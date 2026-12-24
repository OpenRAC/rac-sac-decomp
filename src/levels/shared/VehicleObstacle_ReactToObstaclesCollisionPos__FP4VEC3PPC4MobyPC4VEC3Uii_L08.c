/* VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii -- 436 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets a vehicle react to the obstacles of one group, each by its kind. Reports
 * the last obstacle that had an effect and returns what kind of reaction it was.
 *
 * The last case tests again that the obstacle is not a ramp, although ramps were handled
 * before; the original code repeats this test.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 forward;                   /* 0x10 */
    VEC4 up;                        /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct ObstacleConfig {
    int field_00;                   /* 0x00 */
    int kind;                       /* 0x04 */
} ObstacleConfig;

typedef struct ObstacleState {
    char pad_00[0xC];
    ObstacleConfig *config;         /* 0x0C */
} ObstacleState;

typedef struct ObstacleGroup {
    const Moby **obstacles;         /* 0x00 */
    int count;                      /* 0x04 */
} ObstacleGroup;

typedef struct Flag {
    unsigned char value;            /* 0x00 */
} Flag;

enum { KIND_JUMP = 1, KIND_IGNORED = 3, KIND_MUST_GO_TO = 4 };
enum { REACTION_NONE = 0, REACTION_JUMP = 1, REACTION_AVOID = 2, REACTION_GO_TO = 4 };

extern ObstacleGroup D_L08_00322508[];

extern int VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *obstacle, VEC3 *pos,
                                                                      const VEC3 *previous);
extern int VehicleObstacle_ReactToJumpObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *obstacle, VEC3 *pos,
                                                                     const VEC3 *previous);
extern int VehicleObstacle_ReactToMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *obstacle, VEC3 *pos,
                                                                         const VEC3 *previous);

static __inline__ int HasFlag(unsigned int flag, unsigned int mask)
{
    return (mask & flag) != 0;
}

/* Every kind but the ramps can be steered around. */
static __inline__ int IsSolid(int kind)
{
    return kind != KIND_JUMP;
}

static __inline__ Flag ReactToSolid(int kind, const Moby *obstacle, VEC3 *pos, const VEC3 *previous)
{
    Flag result;

    result.value = IsSolid(kind)
        && VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos, previous);
    return result;
}

int VehicleObstacle_ReactToObstaclesCollisionPos__FP4VEC3PPC4MobyPC4VEC3Uii(
    VEC3 *pos, const Moby **hit, const VEC3 *previous, unsigned int mask, int group)
{
    ObstacleGroup *list = &D_L08_00322508[group];
    int reaction = REACTION_NONE;
    int i;

    for (i = 0; i < list->count; i++) {
        const Moby *obstacle = list->obstacles[i];
        int kind = ((ObstacleState *)obstacle->state)->config->kind;

        if (obstacle->mode != 1 && HasFlag(1 << kind, mask) && kind != KIND_IGNORED) {
            if (kind == KIND_JUMP) {
                if (mask & 0x40) {
                    if (VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos, previous)) {
                        *hit = obstacle;
                        reaction = REACTION_AVOID;
                    }
                } else if (VehicleObstacle_ReactToJumpObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos, previous)) {
                    *hit = obstacle;
                    reaction = REACTION_JUMP;
                }
            } else if (kind == KIND_MUST_GO_TO) {
                if (reaction == REACTION_NONE
                    && VehicleObstacle_ReactToMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos, previous)) {
                    if (mask & 0x80) {
                        if (VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos, previous)) {
                            *hit = obstacle;
                            reaction = REACTION_AVOID;
                        }
                    } else {
                        *hit = obstacle;
                        reaction = REACTION_GO_TO;
                    }
                }
            } else if (ReactToSolid(kind, obstacle, pos, previous).value) {
                *hit = obstacle;
                reaction = REACTION_AVOID;
            }
        }
    }
    return reaction;
}
