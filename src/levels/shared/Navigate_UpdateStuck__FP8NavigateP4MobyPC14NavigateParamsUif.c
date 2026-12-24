/* Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsUif -- 856 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tries to free a stuck navigator: it is led out of the triggers to avoid, or
 * the way just ahead is probed. Returns 1 when the way is free, otherwise the
 * moby turns toward its target or plays the given animation.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_030CF8.c.
 * The w component of a local vector is stored and not read, as in the retail code.
 */

typedef struct VEC2 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
} VEC2;

typedef struct VEC3 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
} VEC3;

typedef struct VEC4 {
    float x;    /* 0x0 */
    float y;    /* 0x4 */
    float z;    /* 0x8 */
    float w;    /* 0xC */
} VEC4;

typedef struct Moby {
    VEC4 row[3];    /* 0x00 */
    VEC4 pos;       /* 0x30 */
} Moby;

typedef struct Navigate {
    VEC2 target;        /* 0x00 */
    float turnRateX;    /* 0x08 */
    float turnRateZ;    /* 0x0C */
    char pad_10[8];
    void *avoid;        /* 0x18 */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0xC];
    float spring[4];    /* 0x0C */
} NavigateParams;

extern float sqrtf(float x);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const void *triggers, VEC4 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *self, const VEC4 *pos, int now);
extern int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(Navigate *self, Moby *m, const NavigateParams *params, unsigned int flags, float speed);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *self, VEC2 *target, const VEC4 *pos);
extern int func_L01_0095D0(Navigate *self, const VEC3 *point);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *self, const VEC4 *pos, int check, float radius);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *m, float *rateX, float *rateZ, const VEC4 *dir, const float *spring);
extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *m);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *pos, const VEC4 *dir, float k)
{
    Set(out, pos->x + dir->x * k, pos->y + dir->y * k, pos->z + dir->z * k);
}

static __inline__ void DeltaFlat(VEC4 *out, const VEC2 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->y - b->z;
}

static __inline__ float SetFlatLength(VEC4 *v, float wanted)
{
    float square = v->x * v->x + v->z * v->z;
    float length;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(square);
    square = wanted / length;
    v->x = square * v->x;
    v->z = square * v->z;
    return length;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

int Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsUif(Navigate *self, Moby *moby, const NavigateParams *params, unsigned int anim, float facing)
{
    VEC4 dir;

    if (self->avoid != 0) {
        Copy(&dir, &moby->pos);
        if (TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(self->avoid, &dir)) {
            VEC4 saved;

            saved.x = self->target.x;
            saved.z = self->target.y;
            saved.y = moby->pos.y;
            saved.w = 1.0f;
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self, &dir, 1);
            Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(self, moby, params, 0, 0.25f);
            Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self, &saved, 1);
            return 0;
        }
    }
    {
        VEC2 target;
        VEC3 probe;
        VEC4 goal;
        float distance;
        float step;
        float length;
        int result;

        Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self, &target, &moby->pos);
        DeltaFlat(&dir, &target, &moby->pos);
        length = SetFlatLength(&dir, 1.0f);
        goal.x = target.x;
        goal.z = target.y;
        goal.y = moby->pos.y;
        goal.w = 1.0f;
        distance = length;
        dir.y = 0.0f;
        step = 0.2f;
        AddScaled(&probe, &moby->pos, &dir, *Min(&distance, &step));
        result = func_L01_0095D0(self, &probe);
        if (result == 0) {
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &self->turnRateX, &self->turnRateZ, &dir, params->spring);
            return 1;
        }
        if (result == 2 && Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(self, &goal, 0, 0.75f) != 0)
            return 1;
        if (MOBY_GetMobyAnim__FPC4Moby(moby) != anim) {
            if (distance > 0.2f && Dot(&moby->row[2], &dir) < facing)
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &self->turnRateX, &self->turnRateZ, &dir, params->spring);
            else
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, 0.15f, 0, 1, 0.0f);
        }
        return 0;
    }
}
