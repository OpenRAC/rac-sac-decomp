/* Begin__20Arena4Camera_Respawn -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides the camera and its bottom half, puts it at the respawn point and
 * resets the flight along the respawn curve.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct Arena4CameraParams {
    char pad_00[0x34];
    Moby *cameraBottom;             /* 0x34 */
    char pad_38[0x14];
    float respawnDelay;             /* 0x4C */
    const MATRIX4 *respawnMatrix;   /* 0x50 */
    const void *respawnTrigger;     /* 0x54 */
    const void *respawnCurve;       /* 0x58 */
} Arena4CameraParams;

typedef struct RespawnData {
    VEC3 pos;                       /* 0x00 */
    float speed;                    /* 0x0C */
    float angle;                    /* 0x10 */
    int step;                       /* 0x14 */
    float timer;                    /* 0x18 */
    unsigned char curveIndex;       /* 0x1C */
} RespawnData;

typedef struct StateMachine {
    char pad_00[0xC];
    RespawnData *data;              /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Arena4Camera_Respawn {
    int unk_00;
    StateMachine *machine;          /* 0x04 */
} Arena4Camera_Respawn;

typedef struct ContentVtable {
    char pad_00[0x10];
    short adjustment;               /* 0x10 */
    int (*setCollisionFilter)(void *self, int include, int exclude);   /* 0x14 */
} ContentVtable;

typedef struct Arena4CameraContent {
    int unk_00;
    const ContentVtable *vtbl;      /* 0x04 */
} Arena4CameraContent;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Arena4CameraParams *params;     /* 0x54 */
    Arena4CameraContent *content;   /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
};

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__20Arena4Camera_Respawn(Arena4Camera_Respawn *self)
{
    RespawnData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    Arena4CameraParams *params = moby->params;
    Arena4CameraContent *content = moby->content;

    data->step = 0;
    moby->flags |= 0x20;
    params->cameraBottom->flags |= 0x20;
    CopyMatrix(&moby->matrix, params->respawnMatrix);
    data->timer = params->respawnDelay;
    data->curveIndex = 0;
    CopyPosition(&data->pos, &moby->matrix.row[3]);
    data->speed = 0.0f;
    data->angle = 0.0f;
    content->vtbl->setCollisionFilter((char *)content + content->vtbl->adjustment, -1, 8);
    moby->flags &= ~0x10;
}
