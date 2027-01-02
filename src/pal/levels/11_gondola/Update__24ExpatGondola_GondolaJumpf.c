/* Update__24ExpatGondola_GondolaJumpf -- 1044 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the substates of a jump between gondolas: wait, turn, run to the start
 * point, take off, fly along a quadratic curve and land.
 */

typedef struct VEC3 {
    float x;                    /* 0x0 */
    float y;                    /* 0x4 */
    float z;                    /* 0x8 */
} VEC3;

typedef struct Navigate {
    char pad_00[0x8];
} Navigate;

struct NavigateParams;
struct SpringParams;

typedef struct ExpatState {
    char pad_00[0x58];
    Navigate navigate;          /* 0x58 */
    float turnSpeed;            /* 0x60 */
    float turnAngle;            /* 0x64 */
    char pad_68[0x28];
    float field_90;             /* 0x90 */
    char pad_94[0x5C];
    struct Moby *gondola;       /* 0xF0 */
} ExpatState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x1C];
    struct ExpatState *state;   /* 0x58 */
} Moby;

typedef struct JumpData {
    float waitTime;             /* 0x00 */
    unsigned int substate;      /* 0x04 */
    VEC3 control;               /* 0x08 */
    float t;                    /* 0x14 */
    unsigned char field_18;     /* 0x18 */
} JumpData;

typedef struct StateMachine {
    char pad_00[0xC];
    JumpData *data;             /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct ExpatGondola_GondolaJump {
    char pad_00[0x4];
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x4];
    struct ExpatGondola_GondolaJump *desiredState; /* 0x0C */
    VEC3 start;                 /* 0x10 */
    VEC3 end;                   /* 0x1C */
    Moby *target;               /* 0x28 */
    unsigned char hasTarget;    /* 0x2C */
    unsigned char runToStart;   /* 0x2D */
    unsigned char turnToEnd;    /* 0x2E */
} ExpatGondola_GondolaJump;

extern float G_yClampDist;
extern const struct SpringParams D_L11_002C5108;

extern void ExpatShared_UpdateIdleAnim__FP4Mobyf(Moby *moby, float blend);
extern const struct NavigateParams *ExpatShared_GetNavParamsRun__Fv(void);
extern int Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *navigate, Moby *moby, const struct NavigateParams *params, unsigned int flags, float yClamp);
extern float GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(void *matrix, float *speed, float *angle, const VEC3 *target, const struct SpringParams *spring);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern ExpatGondola_GondolaJump *GetDesiredStateDefault__12StateMachine(StateMachine *self);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float radius, float height, unsigned int flags);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int checkLoop);
extern void ExpatGondola_Moved__FP4Moby(Moby *moby);
extern void ChangeSubstate__24ExpatGondola_GondolaJumpUi(ExpatGondola_GondolaJump *self, unsigned int substate);
extern void Begin__24ExpatGondola_GondolaJump(ExpatGondola_GondolaJump *self);

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void SetVec3(VEC3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *b < *a ? b : a;
}

static __inline__ void QuadraticCurve(VEC3 *out, const VEC3 *a, const VEC3 *b, const VEC3 *c, float t)
{
    float u = 1.0f - t;
    float wa = u * u;
    float wb = u * (2.0f * t);
    float wc = t * t;

    out->x = a->x * wa + b->x * wb + c->x * wc;
    out->y = a->y * wa + b->y * wb + c->y * wc;
    out->z = a->z * wa + b->z * wb + c->z * wc;
}

void Update__24ExpatGondola_GondolaJumpf(ExpatGondola_GondolaJump *self, float dt)
{
    JumpData *data = self->machine->data;
    Moby *moby = self->machine->moby;
    ExpatState *state = moby->state;
    int inAir = 1;
    int running;

    switch (data->substate) {
    case 0:
        ExpatShared_UpdateIdleAnim__FP4Mobyf(moby, 0.12f);
        data->waitTime -= 1.0f;
        if (data->waitTime <= 0.0f) {
            if (self->runToStart) {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 2);
            } else if (self->turnToEnd) {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 1);
            } else {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 3);
            }
        }
        break;
    case 2:
        running = Navigate_GoToPoint__FP8NavigateP4MobyPC14NavigateParamsUif(&state->navigate, moby, ExpatShared_GetNavParamsRun__Fv(), 0, G_yClampDist);
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
        if (running == 0) {
            if (self->turnToEnd) {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 1);
            } else {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 3);
            }
        } else {
            self->desiredState = GetDesiredStateDefault__12StateMachine(self->machine);
        }
        break;
    case 1:
        if (GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &state->turnSpeed, &state->turnAngle, &self->end, &D_L11_002C5108) >= 0.95f) {
            ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 3);
        }
        break;
    case 3:
        if (MOBY_GetMobyAnimTime__FPC4Moby(moby) > 0.2f) {
            if (state->gondola != 0) {
                state->gondola = 0;
                CopyVec3(&self->start, &moby->pos);
                SetVec3(&data->control, (self->start.x + self->end.x) * 0.5f, *Min(&self->end.y, &self->start.y),
                        (self->start.z + self->end.z) * 0.5f);
                data->control.y += 4.0f;
            }
        } else {
            inAir = 0;
        }
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 4);
        }
        /* fall through */
    case 4:
        if (inAir) {
            data->t += 1.0f / 25.0f;
            QuadraticCurve(&moby->pos, &self->start, &data->control, &self->end, data->t);
            GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, &state->turnSpeed, &state->turnAngle, &self->end, &D_L11_002C5108);
            GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
            ExpatGondola_Moved__FP4Moby(moby);
            if (data->t >= 1.0f) {
                ChangeSubstate__24ExpatGondola_GondolaJumpUi(self, 5);
            }
        }
        break;
    case 5:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            if (data->field_18) {
                state->field_90 += 15.0f;
            }
            self->desiredState = GetDesiredStateDefault__12StateMachine(self->machine);
            if (self->desiredState == self) {
                self->hasTarget = 0;
                Begin__24ExpatGondola_GondolaJump(self);
            }
        }
        break;
    }
}
