/* Update__16BoltThief_Patrolf -- 524 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the thief along its patrol curve, pausing at marked points and turning
 * round at the ends, and remembers where it was as the place to return to.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct CurvePoint {
    VEC3 pos;                         /* +0x00 */
    int pause;                        /* +0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                        /* +0x00 */
    CurvePoint *points;               /* +0x04 */
} Curve;

typedef struct PatrolParams {
    char pad_00[0x3E];
    unsigned char turnAtEnds;         /* +0x3E */
    char pad_3F[1];
    const Curve *curve;               /* +0x40 */
} PatrolParams;

typedef struct BoltThiefContent {
    char pad_00[0x78];
    MATRIX4 homeMatrix;               /* +0x78 */
} BoltThiefContent;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    char pad_40[0x14];
    PatrolParams *params;             /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct PatrolData {
    VEC3 target;                      /* +0x00 */
    float turnSpeed;                  /* +0x0C */
    float turnAngle;                  /* +0x10 */
    unsigned int substate;            /* +0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    PatrolData *data;                 /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_Patrol {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
    const void *vtbl;                 /* +0x08 */
    unsigned char forwards;           /* +0x0C */
    unsigned char point;              /* +0x0D */
} BoltThief_Patrol;

typedef struct SpringParams { float unk_00, unk_04, unk_08; } SpringParams;

extern const SpringParams D_L16_002B77DC;
extern const float D_L16_002B77E8;
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *point, float speed, float smooth, int forwards, VEC3 *dir, float *moved, int loop);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern void BoltThief_Moved__FP4Moby(Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern void ChangeSubstate__16BoltThief_PatrolUi(BoltThief_Patrol *self, unsigned int substate);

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

void Update__16BoltThief_Patrolf(BoltThief_Patrol *self, float dt)
{
    PatrolData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    PatrolParams *params = moby->params;
    BoltThiefContent *content = moby->content;

    switch (data->substate) {
    case 0: {
        unsigned char point = self->point;

        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->matrix.pos, &data->target, params->curve, &self->point, D_L16_002B77E8, 1.1f, self->forwards, 0, 0, 1)) {
            if (params->turnAtEnds) {
                self->forwards ^= 1;
                ChangeSubstate__16BoltThief_PatrolUi(self, 1);
            }
        }
        if (point != self->point) {
            if (params->curve->points[self->point].pause)
                ChangeSubstate__16BoltThief_PatrolUi(self, 1);
        }
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix, &data->turnSpeed, &data->turnAngle, &data->target, &D_L16_002B77DC);
        GU_DamageBreakables__FPC4VEC3fUi(&moby->matrix.pos, 0.75f, 0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->matrix.pos, 0.2f, 0, 1);
        BoltThief_Moved__FP4Moby(moby);
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__16BoltThief_PatrolUi(self, 0);
        break;
    }
    CopyMatrix(&content->homeMatrix, &moby->matrix);
}
