/* VehicleObstacle_MakeValidPos__FP4VEC3i -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a position out of every obstacle of one vehicle section and tells whether any
 * of them moved it.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct ObstacleConfig {
    unsigned int id;                /* 0x00 */
    int reaction;                   /* 0x04 */
} ObstacleConfig;

typedef struct ObstacleState {
    char pad_00[0xC];
    ObstacleConfig *config;         /* 0x0C */
} ObstacleState;

typedef struct Moby {
    char pad_00[0x44];
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ObstacleState *state;           /* 0x58 */
} Moby;

typedef struct ObstacleList {
    Moby **mobys;                   /* 0x00 */
    int count;                      /* 0x04 */
} ObstacleList;

/* The obstacles of each section; the sections count from 1. */
extern ObstacleList D_L08_00322510[];
extern const VEC3 G_AtVector;
extern int VehicleObstacle_ClampInMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *self,
                                                                          VEC3 *pos,
                                                                          const VEC3 *direction);
extern int VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(const Moby *self, VEC3 *pos,
                                                                       const VEC3 *direction);

int VehicleObstacle_MakeValidPos__FP4VEC3i(VEC3 *pos, int section)
{
    ObstacleList *list = &D_L08_00322510[section - 1];
    int moved = 0;
    int i;

    for (i = 0; i < list->count; i++) {
        const Moby *obstacle = list->mobys[i];
        int result;

        if (obstacle->state->config->reaction == 4)
            result = VehicleObstacle_ClampInMustGoToObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos,
                                                                                   &G_AtVector);
        else
            result = VehicleObstacle_ReactToAvoidObstacle__FPC4MobyP4VEC3PC4VEC3(obstacle, pos,
                                                                                &G_AtVector);
        moved |= result != 0;
    }
    return moved;
}
