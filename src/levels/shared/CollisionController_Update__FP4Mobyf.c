/* CollisionController_Update__FP4Mobyf -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gathers the active entries of the controller and runs the collision passes
 * that its parameters enable.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

struct Navigate;
struct Moby;

typedef struct CollisionVTable {
    float (*getRadius)(struct Moby *moby);  /* 0x00 */
    int (*isChasing)(struct Moby *moby);    /* 0x04 */
} CollisionVTable;

typedef struct CollisionEntry {
    struct Moby *moby;                      /* 0x00 */
    struct Navigate *navigate;              /* 0x04 */
    float moveX;                            /* 0x08 */
    float moveZ;                            /* 0x0C */
    unsigned int flags;                     /* 0x10 */
    const CollisionVTable *vtable;          /* 0x14 */
} CollisionEntry;

typedef struct ControllerState {
    CollisionEntry entries[16];             /* 0x000 */
    unsigned char nextEnvEntry;             /* 0x180 */
} ControllerState;

typedef struct ColCtrlr_UpdateData {
    CollisionEntry *entry;                  /* 0x00 */
    VEC4 pos;                               /* 0x04 */
    float radius;                           /* 0x14 */
    unsigned int count;                     /* 0x18 */
    unsigned int index;                     /* 0x1C */
} ColCtrlr_UpdateData;

typedef struct ControllerParams {
    unsigned char envCollision;             /* 0x00 */
    unsigned char entityCollision;          /* 0x01 */
    unsigned char playerCollision;          /* 0x02 */
    unsigned char obstacles;                /* 0x03 */
} ControllerParams;

typedef struct Moby {
    char pad_00[0x54];
    ControllerParams *params;               /* 0x54 */
    ControllerState *state;                 /* 0x58 */
} Moby;

extern unsigned int CollisionController_UpdateEntries__FP4MobyP19ColCtrlr_UpdateDatafPUc(Moby *self, ColCtrlr_UpdateData *data, float dt, unsigned char *envIndex);
extern void CollisionController_EntityCollision__FP19ColCtrlr_UpdateDataUi(ColCtrlr_UpdateData *data, unsigned int count);
extern void CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi(ColCtrlr_UpdateData *data, unsigned int count);
extern void CollisionController_EnvCollision__FP19ColCtrlr_UpdateDataUiPUcUc(ColCtrlr_UpdateData *data, unsigned int count, unsigned char *nextEntry, unsigned char envIndex);
extern void CollisionController_PlayerCollision__FP19ColCtrlr_UpdateDataUi(ColCtrlr_UpdateData *data, unsigned int count);

void CollisionController_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerState *state = self->state;
    ControllerParams *params = self->params;
    ColCtrlr_UpdateData data[16];
    unsigned char envIndex = 0;
    unsigned int count = CollisionController_UpdateEntries__FP4MobyP19ColCtrlr_UpdateDatafPUc(self, data, dt, &envIndex);

    if (count != 0) {
        if (params->entityCollision) {
            CollisionController_EntityCollision__FP19ColCtrlr_UpdateDataUi(data, count);
        }
        if (params->obstacles) {
            CollisionController_HandleObstacles__FP19ColCtrlr_UpdateDataUi(data, count);
        }
        if (params->envCollision) {
            CollisionController_EnvCollision__FP19ColCtrlr_UpdateDataUiPUcUc(data, count, &state->nextEnvEntry, envIndex);
        }
        if (params->playerCollision) {
            CollisionController_PlayerCollision__FP19ColCtrlr_UpdateDataUi(data, count);
        }
    }
}
