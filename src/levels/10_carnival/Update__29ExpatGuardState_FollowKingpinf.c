/* Update__29ExpatGuardState_FollowKingpinf -- 556 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the guard at its place in the formation around the Kingpin, or idles
 * until the Kingpin moves on.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

struct Navigate;
struct GuardVars;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    struct Navigate *navigate;  /* 0x54 */
    struct GuardVars *vars;     /* 0x58 */
} Moby;

typedef struct GuardVars {
    char pad_00[0x24];
    Moby *kingpin;              /* 0x24 */
    char pad_28[0x28];
    VEC2 formationPos;          /* 0x50 */
    char pad_58[0x49];
    unsigned char unk_A1;       /* 0xA1 */
} GuardVars;

typedef struct FollowData {
    float waitTime;             /* 0x00 */
    unsigned int substate;      /* 0x04 */
} FollowData;

typedef struct StateOwner {
    char pad_00[0xC];
    FollowData *data;     /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct FollowKingpinState {
    int unk_00;
    StateOwner *owner;          /* 0x04 */
} FollowKingpinState;

struct NavigateParams { int data[4]; };

extern const struct NavigateParams D_L10_002ADFD0;
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *out, const MATRIX4 *m, const VEC4 *v);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);
extern int Kingpin_CheckIfMoving__FP4Moby(Moby *kingpin);
extern void Kingpin_GetWalkMat__FP4MobyP7MATRIX4(Moby *kingpin, MATRIX4 *out);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);
extern const struct NavigateParams *ExpatShared_GetNavParamsWalk__Fv(void);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern int ExpatGuard_CheckWorthWalkingTo__FP4Moby(Moby *moby);
extern int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, const struct NavigateParams *params);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern void ChangeSubstate__29ExpatGuardState_FollowKingpinUi(FollowKingpinState *self, unsigned int substate);

static __inline__ void SetVec4(VEC4 *out, float x, float y, float z, float w)
{
    out->x = x;
    out->y = y;
    out->z = z;
    out->w = w;
}

static __inline__ float DistSqXZ(const VEC3 *a, const VEC4 *b)
{
    float dx = a->x - b->x;
    float dz = a->z - b->z;

    return dx * dx + dz * dz;
}

void Update__29ExpatGuardState_FollowKingpinf(FollowKingpinState *self, float dt)
{
    Moby *moby = self->owner->moby;
    FollowData *data = self->owner->data;
    GuardVars *vars = moby->vars;
    int moving = Kingpin_CheckIfMoving__FP4Moby(vars->kingpin);

    switch (data->substate) {
    case 12: {
        VEC4 point;
        MATRIX4 walkMat;
        const struct NavigateParams *params;
        int walking;

        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ExpatGuard_BlendToWalk__FP4Moby(moby);

        SetVec4(&point, vars->formationPos.x, 0.0f, vars->formationPos.y, 1.0f);
        Kingpin_GetWalkMat__FP4MobyP7MATRIX4(vars->kingpin, &walkMat);
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&point, &walkMat, &point);

        if (DistSqXZ(&moby->pos, &point) > 0.9f * 0.9f || !moving)
            params = ExpatShared_GetNavParamsWalk__Fv();
        else
            params = &D_L10_002ADFD0;
        ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &point);

        if (!ExpatGuard_CheckWorthWalkingTo__FP4Moby(moby)) {
            ChangeSubstate__29ExpatGuardState_FollowKingpinUi(self, 13);
            data->waitTime = 0.0f;
        } else {
            walking = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, params);
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
            if (!moving && !walking)
                ChangeSubstate__29ExpatGuardState_FollowKingpinUi(self, 13);
        }
        break;
    }
    case 13:
        if (moving && ExpatGuard_CheckWorthWalkingTo__FP4Moby(moby)) {
            data->waitTime -= 1.0f;
            if (data->waitTime <= 0.0f) {
                data->waitTime = 0.0f;
                ChangeSubstate__29ExpatGuardState_FollowKingpinUi(self, 12);
                break;
            }
        }
        ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.3f);
        break;
    }
}
