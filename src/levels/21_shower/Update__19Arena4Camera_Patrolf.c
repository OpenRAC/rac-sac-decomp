/* Update__19Arena4Camera_Patrolf -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the arena camera along its patrol curve, turning towards the next
 * point and waiting two seconds at the stops, then refreshes the copy of its
 * matrix.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct SpringParams { float unk_00, unk_04, unk_08; } SpringParams;

typedef struct CurvePoint {
    VEC3 pos;                       /* 0x00 */
    int stop;                       /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                      /* 0x00 */
    CurvePoint *points;             /* 0x04 */
} Curve;

typedef struct CameraParams {
    char pad_00[0x38];
    const Curve *curve;             /* 0x38 */
    unsigned char pingPong;         /* 0x3C */
} CameraParams;

typedef struct CameraVars {
    char pad_00[0x14];
    MATRIX4 matrix;                 /* 0x14 */
} CameraVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    CameraParams *params;           /* 0x54 */
    CameraVars *vars;               /* 0x58 */
} Moby;

/* The movement data shared by the states of the camera. */
typedef struct NavigateData {
    VEC3 target;                    /* 0x00 */
    float turnSpeed;                /* 0x0C */
    float turnAngle;                /* 0x10 */
    int waiting;                    /* 0x14 */
    float waitTime;                 /* 0x18 */
} NavigateData;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;              /* 0x0C */
    float speed;                    /* 0x18 */
} NavigateParams;

typedef struct StateMachine {
    char pad_00[0xC];
    NavigateData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct Arena4Camera_Patrol {
    char pad_00[0x4];
    StateMachine *machine;          /* 0x04 */
    char pad_08[0x4];
    const NavigateParams *config;   /* 0x0C */
    unsigned char forward;          /* 0x10 */
    char pad_11;
    unsigned char point;            /* 0x12 */
} Arena4Camera_Patrol;

extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(MATRIX4 *matrix,
    float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target,
    const Curve *curve, unsigned char *point, float speed, float radius, unsigned char forward,
    VEC3 *direction, float *distance, unsigned char flat);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const MATRIX4 *matrix, float radius, float height,
                                                 unsigned int flags);
extern void Arena4Camera_UpdateHover__FP4Moby(Moby *moby);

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

void Update__19Arena4Camera_Patrolf(Arena4Camera_Patrol *self, float dt)
{
    NavigateData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    CameraParams *params = moby->params;
    CameraVars *vars = moby->vars;

    switch (data->waiting) {
    case 0: {
        unsigned char point = self->point;

        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(&moby->matrix,
                &data->turnSpeed, &data->turnAngle, &data->target, &self->config->turn) > -0.1f) {
            if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->matrix.row[3],
                    &data->target, params->curve, &self->point, self->config->speed, 1.1f,
                    self->forward, 0, 0, 1)) {
                if (params->pingPong) {
                    self->forward ^= 1;
                    data->waiting = 1;
                }
            }
            if (point != self->point && params->curve->points[self->point].stop) {
                data->waiting = 1;
            }
            GU_DamageBreakables__FPC7MATRIX4ffUi(&moby->matrix, 0.75f, 0.75f, 0);
        }
        break;
    }
    case 1:
        data->waitTime += dt;
        if (data->waitTime > 2.0f) {
            data->waitTime = 0.0f;
            data->waiting = 0;
        }
        break;
    }
    Arena4Camera_UpdateHover__FP4Moby(moby);
    CopyMatrix(&vars->matrix, &moby->matrix);
}
