/* Update__11GetOnScreenf -- 444 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks the enemy to a point ahead of the player in the direction the camera
 * faces. Plays animation 6 while the enemy moves and animation 0 while it does not.
 * The results of the two navigation calls are not used.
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

typedef struct Navigate Navigate;
struct NavigateParams;

typedef struct EnemyData {
    char pad_00[0x11C];
    float onScreenTime;             /* 0x11C */
} EnemyData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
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
extern float G_yClampDist;
extern const struct NavigateParams D_L23_00244360;
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby,
    const struct NavigateParams *params, unsigned int flags, float yClamp);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                               int restart, int loop, float start);
extern void MOBY_Moved__FP4Moby(Moby *moby);

static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ float DistanceSq(const VEC3 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

void Update__11GetOnScreenf(GetOnScreen *self, float dt)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;
    Navigate *navigate = moby->navigate;
    const MATRIX4 *camera;
    VEC3 target;
    VEC3 previous;

    data->onScreenTime += 1.0f / 25.0f;
    camera = GetCameraMatrix();
    target.x = g_pActivePlayer->pos.x + camera->row[2].x * 15.0f;
    target.z = g_pActivePlayer->pos.z + camera->row[2].z * 15.0f;
    target.y = moby->pos.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(navigate, &target, 1);
    Copy(&previous, &moby->pos);
    Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L23_00244360, 0, G_yClampDist);
    if (DistanceSq(&moby->pos, &previous) >= 0.001f) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 6) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
        }
    } else {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != 0) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    }
    MOBY_Moved__FP4Moby(moby);
}
