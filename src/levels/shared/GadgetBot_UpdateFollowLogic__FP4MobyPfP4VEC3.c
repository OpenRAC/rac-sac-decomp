/* GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3 -- 1032 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a gadget bot one step along its path while it follows the player. The bot does not walk where there is
 * no floor ahead: it then stops and turns towards its goal, as it does when its way is blocked. When it has
 * arrived it turns the way the player faces. When the bot has moved and has no floor under it after the
 * collision with the world, it gets back the position it had before that collision.
 * On a blocked way the position of the bot is also copied onto itself; nothing of that copy is left in the game.
 * Its trace is a pair of registers: the height goes through the second floating-point register and the goal
 * through the first, the other way round than in the same lines for a missing floor.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Navigate {
    float goalX;                    /* 0x00 */
    float goalZ;                    /* 0x04 */
    float turnAngle;                /* 0x08 */
    float turnSpeed;                /* 0x0C */
    char pad_10[8];
    const void *avoids;             /* 0x18 */
    float speed;                    /* 0x1C */
    float unk_20;                   /* 0x20 */
    float unk_24;                   /* 0x24 */
} Navigate;

typedef struct SpringParams { float unk_00, unk_04, unk_08; } SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;              /* 0x0C */
    float radius;                   /* 0x18 */
} NavigateParams;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    Navigate *navigate;             /* 0x54 */
} Moby;

typedef struct CollSurfaceInfo { char pad_00[0x20]; } CollSurfaceInfo;

extern int G_levelId;
extern const float G_yClampDist;
extern const NavigateParams D_L04_002CCC88;
extern float sqrtf(float x);
extern const void *GadgetBotController_GetNavAvoids__Fv(void);
extern Moby *GadgetBot_GetPlayer__Fv(void);
extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(
    float *height, CollSurfaceInfo *surface, const VEC3 *from, float bottom, int mask, int flags);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(
    Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float clampDistance);
extern int Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsUif(
    Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int a, float b);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
    void *matrix, float *angle, float *speed, const VEC3 *target, const SpringParams *params);
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
    void *matrix, float *angle, float *speed, const VEC3 *direction, const SpringParams *params);
extern int GadgetBot_CollideWithWorld__FP4Mobyff(Moby *moby, float radius, float height);
extern int GadgetBot_SmoothClampToFloor__FP4MobyPfT1(Moby *moby, float *speed, float *distance);
extern void GadgetBot_Moved__FP4Moby(Moby *moby);
extern void GadgetBot_UpdateRunAnim__FP4Mobyff(Moby *moby, float speed, float threshold);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ float DistanceSquared(const VEC3 *a, const VEC3 *b)
{
    float x = a->x - b->x;
    float y = a->y - b->y;
    float z = a->z - b->z;

    return x * x + y * y + z * z;
}

static __inline__ float Max(const float *a, float b)
{
    return *a < b ? b : *a;
}

static __inline__ void Stop(Navigate *navigate)
{
    navigate->speed = 0.0f;
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
}

/* Turns towards the goal, at the height of the bot. */
static __inline__ void TurnToGoal(Moby *moby, Navigate *navigate)
{
    VEC3 goal;

    goal.x = navigate->goalX;
    goal.z = navigate->goalZ;
    goal.y = moby->pos.y;
    GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(
        moby, &navigate->turnAngle, &navigate->turnSpeed, &goal, &D_L04_002CCC88.turn);
}

/* Stays in place because the way is blocked. */
static __inline__ void WaitOnPath(Moby *moby, Navigate *navigate)
{
    Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCC88, 3, 0.98f);
    navigate->speed = 0.0f;
    Copy(&moby->pos, &moby->pos);
    navigate->unk_24 = 0.0f;
    navigate->unk_20 = 0.0f;
    TurnToGoal(moby, navigate);
}

/* Stays in place because there is no floor ahead. */
static __inline__ void WaitAtEdge(Moby *moby, Navigate *navigate)
{
    Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCC88, 3, 0.98f);
    Stop(navigate);
    TurnToGoal(moby, navigate);
}

void GadgetBot_UpdateFollowLogic__FP4MobyPfP4VEC3(Moby *moby, float *clampSpeed, VEC3 *lastPos)
{
    Navigate *navigate = moby->navigate;
    VEC3 oldPos;
    CollSurfaceInfo surface;
    VEC3 probe;
    float speed;
    float drop;

    if (G_levelId != 15)
        navigate->avoids = GadgetBotController_GetNavAvoids__Fv();
    Copy(&oldPos, &moby->pos);
    drop = 1000.0f;
    speed = 0.0f;
    AddScaled(&probe, &moby->pos, &moby->forward, Max(&navigate->speed, 0.1f));
    probe.y += 0.275f;
    if (MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&drop, &surface, &probe, 0.525f, 0x38, 0)) {
        int result = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(navigate, moby, &D_L04_002CCC88, 0x40, G_yClampDist);

        if (result == 2) {
            WaitOnPath(moby, navigate);
        } else if (result == 0) {
            GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(
                moby, &navigate->turnAngle, &navigate->turnSpeed, &GadgetBot_GetPlayer__Fv()->forward, &D_L04_002CCC88.turn);
            speed = sqrtf(DistanceSquared(lastPos, &moby->pos));
            Stop(navigate);
            navigate->turnAngle = 0.0f;
            navigate->turnSpeed = 0.0f;
        } else {
            speed = navigate->speed;
        }
    } else {
        WaitAtEdge(moby, navigate);
        speed = navigate->speed;
    }
    if (G_levelId != 15)
        navigate->avoids = 0;
    {
        float radius = D_L04_002CCC88.radius + 0.1f;
        VEC3 step;

        Copy(&step, &moby->pos);
        GadgetBot_CollideWithWorld__FP4Mobyff(moby, radius, radius);
        if (DistanceSquared(&oldPos, &moby->pos) <= 0.001f) {
            speed = 0.0f;
        } else if (!GadgetBot_SmoothClampToFloor__FP4MobyPfT1(moby, clampSpeed, 0)) {
            Copy(&moby->pos, &step);
            speed = 0.0f;
        }
    }
    GadgetBot_UpdateRunAnim__FP4Mobyff(moby, speed, 0.001f);
    GadgetBot_Moved__FP4Moby(moby);
    Copy(lastPos, &moby->pos);
}
