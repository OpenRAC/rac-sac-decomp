/* Update__22Lvl07Camera_Suspiciousf -- 268 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera to the place that raised the alert, follows that place when it
 * moves away and starts looking around on arrival. The result of the floor clamp
 * is not used.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct NavigateParams NavigateParams;

typedef struct AlertData {
    char pad_00[0x8];
    VEC2 point;             /* 0x08 */
} AlertData;

typedef struct CameraParams {
    VEC2 target;            /* 0x00 */
    char pad_08[0x30];
    struct Moby *bottom;    /* 0x38 */
} CameraParams;

typedef struct StateData {
    unsigned int substate;  /* 0x00 */
} StateData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x18];
    CameraParams *params;   /* 0x54 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

extern float G_yClampDist;
extern const NavigateParams D_L01_002ACC38;
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(CameraParams *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern void ChangeSubstate__22Lvl07Camera_SuspiciousUi(State *self, unsigned int substate);
extern AlertData *Lvl07CameraBottom_GetAlertData__FP4Moby(Moby *moby);

static __inline__ float DistanceSquared(const VEC2 *a, const VEC2 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;

    return dx * dx + dy * dy;
}

void Update__22Lvl07Camera_Suspiciousf(State *self, float dt)
{
    Moby *moby = self->owner->moby;
    StateData *data = self->owner->data;
    CameraParams *params = moby->params;

    if (data->substate == 0) {
        int moving = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(params, moby, &D_L01_002ACC38, 0, G_yClampDist);

        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.75f, 0.75f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        if (!moving) {
            ChangeSubstate__22Lvl07Camera_SuspiciousUi(self, 1);
        } else {
            AlertData *alert = Lvl07CameraBottom_GetAlertData__FP4Moby(params->bottom);

            if (DistanceSquared(&alert->point, &params->target) > 1.0f) {
                ChangeSubstate__22Lvl07Camera_SuspiciousUi(self, 0);
            }
        }
    }
}
