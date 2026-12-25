/* CanActivate__11GetOnScreen -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Lets the enemy walk into view when its target is inside its trigger, it has not
 * tried for too long and it stands outside the view of the camera.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct EnemyData {
    char pad_00[0x28];
    void *triggers;                 /* 0x28 */
    char pad_2C[8];
    unsigned int target;            /* 0x34 */
    char pad_38[0xE4];
    float onScreenTime;             /* 0x11C */
} EnemyData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    EnemyData *data;                /* 0x58 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct GetOnScreen {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} GetOnScreen;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(void *triggers, const VEC3 *pos);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (!(scale < 9.5367431640625e-07f)) {
        scale = length / sqrtf(scale);
        v->x = scale * v->x;
        v->y = scale * v->y;
    }
}

static __inline__ float Dot(const VEC2 *a, const VEC2 *b)
{
    return a->x * b->x + a->y * b->y;
}

int CanActivate__11GetOnScreen(GetOnScreen *self)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;
    const MATRIX4 *camera;
    VEC2 view;
    VEC2 offset;

    if (!TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(data->triggers, ENEMYTARGET_GetTargetPos__FUi(data->target))) {
        return 0;
    }
    if (data->onScreenTime >= 5.0f) {
        return 0;
    }
    camera = GetCameraMatrix();
    view.x = camera->row[2].x;
    view.y = camera->row[2].z;
    SetLength(&view, 1.0f);
    offset.x = moby->pos.x - g_pActivePlayer->pos.x;
    offset.y = moby->pos.z - g_pActivePlayer->pos.z;
    SetLength(&offset, 1.0f);
    if (Dot(&view, &offset) <= 0.875f) {
        return 1;
    }
    return 0;
}
