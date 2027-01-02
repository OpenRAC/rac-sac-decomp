/* Update__18Lvl07Camera_Patrolf -- 576 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Moves the camera along its path and lets it wait at the nodes, for a time that
 * can be kept in step with another object, then stores its matrix.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct NavigateParams NavigateParams;

typedef struct PathNode {
    char pad_00[0xC];
    float *extra;           /* 0x0C */
} PathNode;

typedef struct Path {
    int field_00;
    PathNode *nodes;        /* 0x04 */
    char pad_08[0xE];
    unsigned char extraCount; /* 0x16 */
} Path;

typedef struct SyncState {
    char pad_00[0x190];
    int frame;              /* 0x190 */
} SyncState;

typedef struct SyncMoby {
    char pad_00[0x58];
    SyncState *state;       /* 0x58 */
} SyncMoby;

typedef struct CameraParams {
    char pad_00[0x34];
    SyncMoby *sync;         /* 0x34 */
    struct Moby *bottom;    /* 0x38 */
    Path *path;             /* 0x3C */
} CameraParams;

typedef struct CameraState {
    char pad_00[0x2C];
    MATRIX4 matrix;         /* 0x2C */
} CameraState;

typedef struct PatrolData {
    char pad_00[0x14];
    int state;              /* 0x14 */
    float timer;            /* 0x18 */
} PatrolData;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x14];
    CameraParams *params;   /* 0x54 */
    CameraState *state;     /* 0x58 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    PatrolData *data;       /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct Lvl07Camera_Patrol {
    int field_00;
    StateOwner *owner;      /* 0x04 */
    const void *vtbl;       /* 0x08 */
    const NavigateParams *navigate; /* 0x0C */
    unsigned char reverse;  /* 0x10 */
    char pad_11;
    unsigned char node;     /* 0x12 */
} Lvl07Camera_Patrol;

extern int G_levelId;
extern int Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb(
    const CameraParams *params, MATRIX4 *matrix, PatrolData *data, unsigned char *node,
    unsigned char *reverse, const NavigateParams *navigate, int damage);
extern void Lvl07Camera_UpdateHover__FP4Moby(Moby *moby);

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->forward.x = in->forward.x;
    out->forward.y = in->forward.y;
    out->forward.z = in->forward.z;
    out->forward.w = in->forward.w;
    out->right.x = in->right.x;
    out->right.y = in->right.y;
    out->right.z = in->right.z;
    out->right.w = in->right.w;
    out->up.x = in->up.x;
    out->up.y = in->up.y;
    out->up.z = in->up.z;
    out->up.w = in->up.w;
    out->pos.x = in->pos.x;
    out->pos.y = in->pos.y;
    out->pos.z = in->pos.z;
    out->pos.w = in->pos.w;
}

void Update__18Lvl07Camera_Patrolf(Lvl07Camera_Patrol *self, float dt)
{
    PatrolData *data = self->owner->data;
    Moby *moby = self->owner->moby;
    CameraParams *params = moby->params;
    CameraState *state = moby->state;

    switch (data->state) {
    case 0:
        if (Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb(
                params, &moby->matrix, data, &self->node, &self->reverse, self->navigate, 1)) {
            SyncMoby *sync = params->sync;
            Path *path;
            float *extra;
            float wait;

            data->state = 1;
            path = params->path;
            extra = path->nodes[self->node].extra;
            wait = extra[0];
            if (wait <= 0.0f) {
                data->timer = G_levelId == 1 ? 3.0f : 2.0f;
            } else if (path->extraCount == 2 && extra[1] >= 0.0f && sync != 0) {
                int period = (int)(wait * 25.0f);
                int left = (int)(extra[1] * 25.0f) - sync->state->frame % period;

                if (left < 0) {
                    left += period;
                }
                data->timer = left * (1.0f / 25.0f);
            } else {
                data->timer = wait;
            }
        }
        break;
    case 1:
        data->timer -= dt;
        if (data->timer <= 0.0f) {
            data->timer = 0.0f;
            data->state = 0;
        }
        break;
    }
    Lvl07Camera_UpdateHover__FP4Moby(moby);
    CopyMatrix(&state->matrix, &moby->matrix);
}
