/* UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby -- 848 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides what the guard does while it engages: fires when it faces the target and the shot is
 * clear, otherwise picks a point to move to.
 *
 * The last case takes a point in front of the camera. The flat direction of the camera is written
 * over the first two coordinates of that point, and then its second and third coordinates are
 * cleared: the depth of the direction is lost, only its first coordinate is used. When the camera
 * looks almost straight up or down, the direction is not written at all, and the first coordinate of
 * the point is used without having been set.
 * After the source of UpdateFireSubstate__19ExpatState_Engaging.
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

typedef struct Navigate Navigate;

typedef struct Body {
    char pad_00[0xC];
    unsigned short flags;           /* 0x0C */
} Body;

typedef struct GuardData {
    char pad_00[8];
    Body body;                      /* 0x08 */
    char pad_18[0x48];
    float stuckFrames;              /* 0x60 */
} GuardData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

typedef struct ExpatGuardState_Engaging {
    char pad_00[0x10];
    unsigned char field_10;         /* 0x10 */
    unsigned char cooldown;         /* 0x11 */
    char pad_12[2];
    VEC4 navPoint;                  /* 0x14 */
    unsigned int substate;          /* 0x24 */
} ExpatGuardState_Engaging;

extern "C" {
extern const VEC3 D_L10_002ADF98;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern int MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);
extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern int ExpatGuard_MoveIntoFrustum__FP4Moby(Moby *moby);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC3 *from, VEC2 *dir);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ChangeSubstate__24ExpatGuardState_EngagingUi(ExpatGuardState_Engaging *self, unsigned int substate);
extern void SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(ExpatGuardState_Engaging *self, Moby *moby,
                                                                      Navigate *navigate, const VEC4 *point);
extern float sqrtf(float x);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float CAMDRIVER_GetDistance__Fv(void);
}

/* Tests the line from the gun to the target; the enemy's own body is left out of the test. */
static inline unsigned char HasClearShot(Moby *moby, const VEC3 *target)
{
    GuardData *data = moby->data;
    Body *body;
    VEC3 muzzle;
    unsigned char clear;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &moby->matrix, &D_L10_002ADF98);
    body = &data->body;
    body->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, target, 0);
    body->flags &= ~8;
    return clear;
}

static inline void SetAlong(VEC4 *out, const VEC3 *pos, const VEC2 *dir, float dist)
{
    out->x = pos->x + dir->x * dist;
    out->z = pos->z + dir->y * dist;
}

static inline void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

/* The flat part of a vector with a given length; a vector that is too short is left alone. */
static inline void FlatNormalize(VEC2 *out, const VEC4 *v, float length)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-7f)
        return;
    scale = length / sqrtf(scale);
    out->x = scale * v->x;
    out->y = scale * v->z;
}

static inline void ClearHeightAndDepth(VEC4 *v)
{
    v->y = 0.0f;
    v->z = 0.0f;
}

extern "C" void UpdateFireSubstate__24ExpatGuardState_EngagingP4Moby(ExpatGuardState_Engaging *self, Moby *moby)
{
    Navigate *navigate;
    GuardData *data;
    VEC2 dir;
    float dist;
    int ready;

    if (self->substate - 9 < 3)
        return;
    navigate = moby->navigate;
    data = moby->data;
    if (ExpatGuard_MoveIntoFrustum__FP4Moby(moby)) {
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
        return;
    }
    dist = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, (const VEC3 *)&moby->matrix.row[3], &dir);
    ready = 0;
    if (self->cooldown == 0 && dir.x * moby->matrix.row[2].x + dir.y * moby->matrix.row[2].z >= 0.99f)
        ready = 1;
    if (ready && (dist < 3.5f || data->stuckFrames != 0.0f || self->field_10 == 0)) {
        VEC3 aim;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &aim);
        if (HasClearShot(moby, &aim))
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 9);
        else
            ChangeSubstate__24ExpatGuardState_EngagingUi(self, 7);
    } else if (dist < 5.0f) {
        SetAlong(&self->navPoint, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -5.0f);
        SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &self->navPoint);
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
    } else if (dist <= 15.0f && ready) {
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 9);
    } else if (dist > 15.0f) {
        SetAlong(&self->navPoint, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -15.0f);
        SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &self->navPoint);
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
    } else {
        MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
        float ahead = CAMDRIVER_GetDistance__Fv() + 10.0f;
        VEC4 point;

        FlatNormalize((VEC2 *)&point, &camera->row[2], ahead);
        ClearHeightAndDepth(&point);
        Add(&point, &point, &camera->row[3]);
        SetNavPoint__24ExpatGuardState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &point);
        ChangeSubstate__24ExpatGuardState_EngagingUi(self, 6);
    }
}
