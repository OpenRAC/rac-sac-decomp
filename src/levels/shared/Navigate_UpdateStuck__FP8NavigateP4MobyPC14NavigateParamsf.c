/* Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsf -- 948 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees an object that is stuck: first out of a blocked area, then by checking the
 * next step towards its target and moving it back to valid ground, while it keeps
 * turning to the target. Returns 1 when the way is free again. The w component of
 * the next position is never set, and that of the saved target is set but never read.
 * The next position is moved to valid ground as well, but is not used afterwards. The
 * results of the calls that set the target, follow it, read it, correct a position
 * and turn the object are dropped, and the time step is not used.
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

typedef struct SpringParams {
    float data[2];
} SpringParams;

typedef struct NavigateParams {
    char pad_00[0xC];
    SpringParams turn;                      /* 0x0C */
} NavigateParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} Moby;

typedef struct Navigate {
    VEC2 target;                            /* 0x00 */
    float turnAngle;                        /* 0x08 */
    float turnSpeed;                        /* 0x0C */
    char pad_10[8];
    Moby *triggers;                         /* 0x18 */
} Navigate;

extern float sqrtf(float x);
extern int TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *triggers, VEC4 *point);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(Navigate *navigate, const VEC3 *pos, int now);
extern int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(Navigate *navigate, Moby *moby, const NavigateParams *params, unsigned int flags, float yClamp);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *navigate, VEC2 *target, const VEC4 *pos);
extern int func_L01_0095D0(Navigate *navigate, VEC4 *pos);
extern int Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(const Navigate *navigate, const VEC4 *pos, int checkFloor, float height);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(Moby *moby, float *angle, float *speed, const VEC3 *dir, const SpringParams *spring);

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ const float *Least(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

/* Gives the vector a length of one; returns the length it had. */
static __inline__ float Normalize(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;
    float one = 1.0f;
    float length;

    if (scale < 9.53674316e-07f) {
        return 0.0f;
    }
    length = sqrtf(scale);
    scale = one / length;
    v->x = scale * v->x;
    v->z = scale * v->z;
    return length;
}

/* Sets the flat direction from a position to the target. */
static __inline__ void DirectionTo(VEC3 *dir, const VEC2 *target, const VEC4 *pos)
{
    dir->x = target->x - pos->x;
    dir->z = target->y - pos->z;
}

static __inline__ void AddScaled(VEC4 *out, const VEC4 *pos, const VEC3 *dir, float amount)
{
    out->x = pos->x + dir->x * amount;
    out->y = pos->y + dir->y * amount;
    out->z = pos->z + dir->z * amount;
}

int Navigate_UpdateStuck__FP8NavigateP4MobyPC14NavigateParamsf(Navigate *self, Moby *moby, const NavigateParams *params, float dt)
{
    {
        if (self->triggers != 0) {
            VEC4 pos;

            Copy(&pos, &moby->pos);
            if (TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(self->triggers, &pos)) {
                VEC4 target;

                target.x = self->target.x;
                target.z = self->target.y;
                target.y = moby->pos.y;
                target.w = 1.0f;
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self, (VEC3 *)&pos, 1);
                Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC14NavigateParamsUif(self, moby, params, 0, 0.25f);
                Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self, (VEC3 *)&target, 1);
                return 0;
            }
        }
    }
    {
        VEC3 dir;
        VEC2 target;
        VEC4 next;
        VEC4 goal;
        float length;
        float step;
        float most;
        int blocked;

        Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self, &target, &moby->pos);
        DirectionTo(&dir, &target, &moby->pos);
        length = Normalize(&dir);
        step = length;
        dir.y = 0.0f;
        goal.x = target.x;
        goal.z = target.y;
        goal.y = moby->pos.y;
        goal.w = 1.0f;
        most = 0.2f;
        AddScaled(&next, &moby->pos, &dir, *Least(&step, &most));
        blocked = func_L01_0095D0(self, &next);
        if (blocked == 4) {
            if (!Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(self, &moby->pos, 1, 0.75f)) {
                Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, &moby->pos, 0, 4);
            }
            Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, &next, 0, 0);
            DirectionTo(&dir, &target, &moby->pos);
            Normalize(&dir);
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &self->turnAngle, &self->turnSpeed, &dir, &params->turn);
        } else if (blocked == 0) {
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &self->turnAngle, &self->turnSpeed, &dir, &params->turn);
            return 1;
        } else {
            if (blocked == 2 && Navigate_IsValidPos__FPC8NavigatePC4VEC4bf(self, &goal, 0, 0.75f)) {
                return 1;
            }
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(moby, &self->turnAngle, &self->turnSpeed, &dir, &params->turn);
        }
        return 0;
    }
}
