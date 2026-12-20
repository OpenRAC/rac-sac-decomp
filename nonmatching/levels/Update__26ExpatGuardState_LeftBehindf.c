/* Update__26ExpatGuardState_LeftBehindf -- 944 bytes. LEVEL10.REL 0x0D5018 (1 placement).
 *
 * Not a match. Profile divpad:-O2 -G0.
 * First difference: body byte 0x2EA; 9 of 236 words differ.
 * Everything matches through the switch layout and the calls until the last
 * case, where the nav point vector is built. Retail loads the two
 * coordinates first and materializes the 1.0 constant afterwards; the
 * attempt hoists the constant earlier, so the float registers for x, z and
 * the constant are rotated and the stores into the vector come out in a
 * different order. Instruction scheduling and float register allocation
 * class.
 *
 * Per-frame update for the left-behind expat guard state. It runs a
 * four-way substate machine: walk to a nav point, pause on an animation,
 * follow the path curve, and walk back to a nav point. Each path calls
 * shared helpers for animation blending, floor clamping and substate
 * changes.
 *
 * Reopen with the vector components assigned in a different source order
 * (for example writing w before x and z, or filling the vector through a
 * pointer to its fields) so the constant is materialized after the two
 * loads.
 */
typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
} VEC3;

typedef struct {
    float x; /* 0x00 */
    float y; /* 0x04 */
    float z; /* 0x08 */
    float w; /* 0x0C */
} VEC4;

typedef struct {
    float m[4][4];
} MATRIX4;

typedef struct {
    char pad_00[0xC];
    int flag;                /* 0x0C */
} CurvePoint;

typedef struct {
    char pad_00[4];
    CurvePoint *points;      /* 0x04 */
    char pad_08[0xC];
    unsigned short count;    /* 0x14 */
} Curve;

typedef struct {
    unsigned char arrived; /* 0x00 */
    char pad_01[3];
    float timer;           /* 0x04 */
    unsigned int substate;        /* 0x08 */
} LeftBehindData;

typedef struct {
    char pad_00[0x20];
    int anim;                 /* 0x20 */
    MATRIX4 *mat;             /* 0x24 */
    char pad_28[0x14];
    Curve *curve;             /* 0x3C */
    VEC3 target;              /* 0x40 */
    unsigned char index;      /* 0x4C */
    char pad_4D[3];
    float nav_x;              /* 0x50 */
    float nav_z;              /* 0x54 */
} GuardData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                 /* 0x30 */
    char pad_3C[9];
    unsigned char field_45;   /* 0x45 */
    char pad_46[0xE];
    char *field_54;           /* 0x54 */
    GuardData *data;          /* 0x58 */
} Moby;

typedef struct {
    char pad_00[0xC];
    LeftBehindData *data;     /* 0x0C */
    Moby *moby;               /* 0x10 */
} Owner;

typedef struct {
    char pad_00[4];
    Owner *owner;             /* 0x04 */
} ExpatGuardState_LeftBehind;

typedef struct SpringParams SpringParams;

extern SpringParams D_L10_002AE0A0;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int flag);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float c);
extern void ExpatGuard_BlendToWalk__FP4Moby(Moby *moby);
extern void *ExpatShared_GetNavParamsWalk__Fv(void);
extern int ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(Moby *moby, void *params);
extern void GU_ClampToFloor__FP4VEC3fPfb(VEC3 *pos, float f, float *out, int flag);
extern void ExpatGuard_Moved__FP4Moby(Moby *moby);
extern void ExpatGuard_SetNavPoint__FP4MobyP4VEC4(Moby *moby, VEC4 *point);
extern void ChangeSubstate__26ExpatGuardState_LeftBehindUi(ExpatGuardState_LeftBehind *self, unsigned int substate);
extern int GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6(VEC4 *pos, VEC3 *target, Curve *curve, unsigned char *index, float a, float b, int c, VEC3 *d, float *e, int f);
extern void GU_DamageBreakables__FPC7MATRIX4ffUi(const Moby *moby, float a, float b, unsigned int c);
extern void GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(Moby *moby, float *a, float *b, VEC3 *target, SpringParams *spring);
extern void VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(VEC4 *dst, MATRIX4 *mat, VEC4 *src);

void Update__26ExpatGuardState_LeftBehindf(ExpatGuardState_LeftBehind *self, float dt)
{
    unsigned char old_index;
    LeftBehindData *state = self->owner->data;
    Moby *moby = self->owner->moby;
    char *extra = moby->field_54;
    GuardData *gd = moby->data;
    VEC4 v;

    switch (state->substate) {
    case 0:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ExpatGuard_BlendToWalk__FP4Moby(moby);
        }
        {
            int busy = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, ExpatShared_GetNavParamsWalk__Fv());

            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
            if (!busy) {
                if (gd->curve->points[gd->index].flag) {
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
                } else {
                    ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 1);
                }
            }
        }
        break;
    case 2:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            gd->anim = 0x12;
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0x12, 0.3f, 0, 1, 0.0f);
        }
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            if (state->arrived) {
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 3);
            } else {
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 1);
            }
        }
        break;
    case 1:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ExpatGuard_BlendToWalk__FP4Moby(moby);
        }
        old_index = gd->index;
        if (GU_FollowCurveSmooth__FP4VEC4P4VEC3PC5CurvePUcffbT1PfT6((VEC4 *)&moby->pos, &gd->target, gd->curve, &gd->index, 0.0500000045f, 1.2f, 1, 0, 0, 1)) {
            state->arrived = 1;
            if (gd->curve->points[gd->curve->count - 1].flag) {
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
            } else {
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 3);
            }
        } else if (old_index != gd->index) {
            if (gd->curve->points[gd->index].flag) {
                ChangeSubstate__26ExpatGuardState_LeftBehindUi(self, 2);
            }
        }
        GU_DamageBreakables__FPC7MATRIX4ffUi(moby, 0.1f, 0.45f, 0);
        GU_RotateTowardsPos__FP7MATRIX4PfT1PC4VEC3RC12SpringParams(moby, (float *)(extra + 8), (float *)(extra + 0xC), &gd->target, &D_L10_002AE0A0);
        GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
        ExpatGuard_Moved__FP4Moby(moby);
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            ExpatGuard_BlendToWalk__FP4Moby(moby);
        }
        v.x = gd->nav_x;
        v.z = gd->nav_z;
        v.w = 1.0f;
        v.y = 0.0f;
        VEC_MulMat4Vec4__FP4VEC4PC7MATRIX4PC4VEC4(&v, gd->mat, &v);
        ExpatGuard_SetNavPoint__FP4MobyP4VEC4(moby, &v);
        {
            int busy = ExpatGuard_GoToPoint__FP4MobyPC14NavigateParams(moby, ExpatShared_GetNavParamsWalk__Fv());

            GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            ExpatGuard_Moved__FP4Moby(moby);
            if (!busy) {
                moby->field_45 = 0;
                gd->curve = 0;
            }
        }
        break;
    }
}
