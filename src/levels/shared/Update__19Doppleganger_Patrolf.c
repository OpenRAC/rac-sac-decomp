/* Update__19Doppleganger_Patrolf -- 532 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Follows the patrol path while the feet of the walk push off, pausing at the
 * nodes that ask for it and at the end of a path walked back and forth.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    struct MobyAnim *anim;                  /* 0x48 */
    char pad_4C[8];
    struct DopplegangerParams *params;      /* 0x54 */
    struct DopplegangerState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct CurvePoint {
    VEC3 pos;                               /* 0x00 */
    int pause;                              /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int field_00;
    CurvePoint *points;                     /* 0x04 */
    char pad_08[0xC];
    unsigned short count;                   /* 0x14 */
} Curve;

typedef struct DopplegangerParams {
    char pad_00[0x3E];
    unsigned char reverseAtEnd;             /* 0x3E */
    char pad_3F[1];
    const Curve *path;                      /* 0x40 */
} DopplegangerParams;

typedef struct SpringParams {
    float field_00, field_04, field_08;
} SpringParams;

typedef struct MoveConfig {
    char pad_00[0xC];
    SpringParams turn;                      /* 0x0C */
    float speed;                            /* 0x18 */
} MoveConfig;

typedef struct PatrolData {
    VEC3 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x0C */
    float turnAngle;                        /* 0x10 */
    unsigned int substate;                  /* 0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct PatrolData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct PatrolConfig {
    unsigned int moveAnim;                  /* 0x00 */
    unsigned int pauseAnim;                 /* 0x04 */
    const struct MoveConfig *move;          /* 0x08 */
} PatrolConfig;

typedef struct Doppleganger_Patrol {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const PatrolConfig *config;             /* 0x0C */
    unsigned char backwards;                /* 0x10 */
    char pad_11[1];
    unsigned char node;                     /* 0x12 */
} Doppleganger_Patrol;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, const Curve *curve, unsigned char *node, float speed, float smooth, int backwards, VEC3 *velocity, float *distance, int flat);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const SpringParams *spring);
extern void GU_DamageBreakables__FPC4VEC3fUi(const VEC4 *pos, float radius, unsigned int flags);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *position, float height, float *floor, int snap);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ChangeSubstate__19Doppleganger_PatrolUi(Doppleganger_Patrol *self, unsigned int substate);

void Update__19Doppleganger_Patrolf(Doppleganger_Patrol *self, float dt)
{
    Moby *moby = self->machine->moby;
    PatrolData *data = self->machine->data;
    DopplegangerParams *params = moby->params;

    switch (data->substate) {
    case 0: {
        float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);

        if (self->config->moveAnim != 2
            || (time >= 0.5f && time <= 22.0f / 30.0f)
            || (time >= 47.0f / 30.0f && time <= 1.8f)) {
            unsigned char node = self->node;

            if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(&moby->pos, &data->target, params->path, &self->node,
                    self->config->move->speed, 1.15f, self->backwards, 0, 0, 1)) {
                if (params->reverseAtEnd) {
                    self->backwards ^= 1;
                    ChangeSubstate__19Doppleganger_PatrolUi(self, 1);
                }
            }
            if (node != self->node && params->path->points[self->node].pause != 0)
                ChangeSubstate__19Doppleganger_PatrolUi(self, 1);
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &data->turnSpeed, &data->turnAngle,
                &data->target, &self->config->move->turn);
            GU_DamageBreakables__FPC4VEC3fUi(&moby->pos, 0.5f, 0);
            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        }
        break;
    }
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            ChangeSubstate__19Doppleganger_PatrolUi(self, 0);
        break;
    }
}
