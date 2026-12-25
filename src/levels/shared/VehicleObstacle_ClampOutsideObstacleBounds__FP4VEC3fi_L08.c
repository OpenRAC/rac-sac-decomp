/* VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes a sphere out of the inner trigger of every obstacle of one vehicle section.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger {
    char pad_00[0x8C];
} Trigger;

typedef struct ObstacleState {
    char pad_00[0x10];
    Trigger body;                   /* 0x10 */
    Trigger inner;                  /* 0x9C */
} ObstacleState;

typedef struct Moby {
    char pad_00[0x58];
    ObstacleState *state;           /* 0x58 */
} Moby;

typedef struct ObstacleList {
    Moby **mobys;                   /* 0x00 */
    int count;                      /* 0x04 */
} ObstacleList;

/* The obstacles of each section. */
extern ObstacleList D_L08_00322508[];
extern int TRIGGER_ClampSphereOutsideXZ__FPC7TriggerP4VEC3f(const Trigger *trigger, VEC3 *center,
                                                           float radius);

void VehicleObstacle_ClampOutsideObstacleBounds__FP4VEC3fi(VEC3 *pos, float radius, int section)
{
    ObstacleList *list = &D_L08_00322508[section];
    int i;

    for (i = 0; i < list->count; i++)
        TRIGGER_ClampSphereOutsideXZ__FPC7TriggerP4VEC3f(&list->mobys[i]->state->inner, pos, radius);
}
