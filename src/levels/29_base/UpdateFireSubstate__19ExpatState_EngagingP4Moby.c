/* UpdateFireSubstate__19ExpatState_EngagingP4Moby -- 828 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Decides what the enemy does while it engages: fires when it faces the target
 * and the shot is clear, otherwise picks a point to move to.
 *
 * Two of the distance cases have the same body, the shot test with its two outcomes; the
 * original code contains that test twice as well.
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

typedef struct ExpatData {
    char pad_00[8];
    Body body;                      /* 0x08 */
    char pad_18[0x60];
    float stuckFrames;              /* 0x78 */
} ExpatData;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    ExpatData *data;                /* 0x58 */
} Moby;

typedef struct ExpatState_Engaging {
    char pad_00[0x10];
    unsigned char field_10;         /* 0x10 */
    unsigned char cooldown;         /* 0x11 */
    char pad_12[2];
    VEC4 navPoint;                  /* 0x14 */
    unsigned int substate;          /* 0x24 */
} ExpatState_Engaging;

extern const VEC3 D_L29_002C0180;
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern unsigned char MobyUtil_IsShotClear__FPC4VEC3T0b(const VEC3 *from, const VEC3 *to, int flag);
extern void ENEMYTARGET_GetAimPos__FUiP4VEC3(unsigned int index, VEC3 *out);
extern int Expat_MoveIntoFrustum__FP4Moby(Moby *moby);
extern float ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(unsigned int index, const VEC3 *from, VEC2 *dir);
extern VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);
extern void ChangeSubstate__19ExpatState_EngagingUi(ExpatState_Engaging *self, unsigned int substate);
extern void SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(ExpatState_Engaging *self, Moby *moby,
                                                                      Navigate *navigate, const VEC4 *point);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern float CAMDRIVER_GetDistance__Fv(void);

/* Tests the line from the gun to the target; the enemy's own body is left out of the test. */
static __inline__ unsigned char HasClearShot(Moby *moby, const VEC3 *target)
{
    ExpatData *data = moby->data;
    Body *body;
    VEC3 muzzle;
    unsigned char clear;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&muzzle, &moby->matrix, &D_L29_002C0180);
    body = &data->body;
    body->flags |= 8;
    clear = MobyUtil_IsShotClear__FPC4VEC3T0b(&muzzle, target, 0);
    body->flags &= ~8;
    return clear;
}

static __inline__ void CopyPos(VEC4 *out, const VEC3 *pos)
{
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}

static __inline__ void SetAlong(VEC4 *out, const VEC3 *pos, const VEC2 *dir, float dist)
{
    out->x = pos->x + dir->x * dist;
    out->z = pos->z + dir->y * dist;
}

void UpdateFireSubstate__19ExpatState_EngagingP4Moby(ExpatState_Engaging *self, Moby *moby)
{
    Navigate *navigate;
    ExpatData *data;
    VEC2 dir;
    VEC3 aim;
    float dist;
    int ready;

    if (self->substate - 3 < 3)
        return;
    navigate = moby->navigate;
    data = moby->data;
    if (Expat_MoveIntoFrustum__FP4Moby(moby)) {
        ChangeSubstate__19ExpatState_EngagingUi(self, 0);
        return;
    }
    ready = 0;
    dist = ENEMYTARGET_GetTargetDir2D__FUiPC4VEC3P4VEC2(0, (const VEC3 *)&moby->matrix.row[3], &dir);
    if (dir.x * moby->matrix.row[2].x + dir.y * moby->matrix.row[2].z >= 0.99f)
        ready = self->cooldown == 0;
    ENEMYTARGET_GetAimPos__FUiP4VEC3(0, &aim);
    if (ready && (dist < 3.5f || data->stuckFrames != 0.0f || self->field_10 == 0)) {
        if (HasClearShot(moby, &aim))
            ChangeSubstate__19ExpatState_EngagingUi(self, 3);
        else
            ChangeSubstate__19ExpatState_EngagingUi(self, 1);
    } else if (dist < 5.0f) {
        SetAlong(&self->navPoint, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -5.0f);
        SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &self->navPoint);
        ChangeSubstate__19ExpatState_EngagingUi(self, 0);
    } else if (dist <= 8.25f && ready) {
        if (HasClearShot(moby, &aim))
            ChangeSubstate__19ExpatState_EngagingUi(self, 3);
        else
            ChangeSubstate__19ExpatState_EngagingUi(self, 1);
    } else if (dist > 8.25f) {
        SetAlong(&self->navPoint, ENEMYTARGET_GetTargetPos__FUi(0), &dir, -8.25f);
        SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &self->navPoint);
        ChangeSubstate__19ExpatState_EngagingUi(self, 0);
    } else {
        MATRIX4 *camera = CAMDRIVER_GetWorldMatrix__Fv();
        float ahead = CAMDRIVER_GetDistance__Fv() + 5.3f;
        VEC4 point;

        point.w = 1.0f;
        CopyPos(&point, (const VEC3 *)&camera->row[3]);
        point.x += camera->row[2].x * ahead;
        point.z += camera->row[2].z * ahead;
        SetNavPoint__19ExpatState_EngagingP4MobyP8NavigatePC4VEC4(self, moby, navigate, &point);
        ChangeSubstate__19ExpatState_EngagingUi(self, 0);
    }
}
