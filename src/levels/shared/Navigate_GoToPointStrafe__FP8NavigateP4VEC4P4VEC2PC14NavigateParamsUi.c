/* Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi -- 1196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a position one step in the direction the owner looks, and turns that direction towards the target of a
 * path for the next step. Returns 0 when the target is reached, 1 on the way, 2 when the way is blocked, 3 when
 * the owner starts a jump and 4 when it starts to fall. The retail code also clears the level direction before
 * it sets it, and copies it two times before the turn.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct SpringParams {
    float unk_00, unk_04, unk_08;
} SpringParams;

typedef struct NavigateParams {
    float acceleration;     /* 0x00 */
    float deceleration;     /* 0x04 */
    float maxChange;        /* 0x08 */
    SpringParams turn;      /* 0x0C */
    float speed;            /* 0x18 */
    char pad_1C[4];
    float field_20;         /* 0x20 */
    float fallHeight;       /* 0x24 */
} NavigateParams;

typedef struct Navigate {
    char pad_00[8];
    VEC2 turnSpeed;         /* 0x08 */
    Trigger *trigger;       /* 0x10 */
    char pad_14[4];
    Moby *moby;             /* 0x18 */
    float speed;            /* 0x1C */
    float speedRate;        /* 0x20 */
    float fallSpeed;        /* 0x24 */
    char pad_28[9];
    unsigned char mode;     /* 0x31 */
    unsigned char canFall;  /* 0x32 */
} Navigate;

extern float sqrtf(float x);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *self, VEC2 *target, const VEC4 *pos);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const Trigger *trigger, VEC4 *point);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC4 *pos, float height, float *floor, int snap);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *self, VEC4 *pos);
extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *self, VEC4 *pos, unsigned char *moved, unsigned int flags);
extern int func_L01_009178(Navigate *self, VEC4 *dir, VEC4 *pos, const VEC2 *target, VEC2 *facing);
extern int func_L01_0091A0(Navigate *self, VEC4 *pos, VEC4 *dir, const NavigateParams *params, unsigned int flags);
extern void GU_RotateAboutYSafe__FP4VEC2T0RC4VEC2RC12SpringParams(VEC2 *facing, VEC2 *speed, const VEC2 *goal, const SpringParams *spring);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(float *speed, float goal, float *rate, float acceleration, float deceleration, float maxChange);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void CopyVec4(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

static __inline__ int IsZero(float v)
{
    return __builtin_fabsf(v) <= 0.00001f;
}

static __inline__ void ClampToTrigger(Navigate *self, VEC4 *pos, unsigned char clamp)
{
    if (clamp && self->trigger != 0) {
        TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(self->trigger, pos);
    }
}

static __inline__ void ScaleXZ(VEC4 *out, const VEC4 *v, float scale)
{
    out->x = scale * v->x;
    out->z = scale * v->z;
}

static __inline__ float LengthSqXZ(const VEC4 *v)
{
    return v->x * v->x + v->z * v->z;
}

/* Gives the level part of a direction a new length and returns the old one, or zero when it is too short. */
static __inline__ float SetLengthXZ(VEC4 *dir, float wanted)
{
    /* The squared length, then the scale: the retail code keeps both in one place. */
    float scale = LengthSqXZ(dir);
    float length;

    if (scale < 9.5367431640625e-7f)
        return 0.0f;
    length = sqrtf(scale);
    scale = wanted / length;
    ScaleXZ(dir, dir, scale);
    return length;
}

static __inline__ void GetXZ(VEC2 *out, const VEC4 *v)
{
    VEC2 result;

    memset(&result, 0, sizeof(result));
    result.x = v->x;
    result.y = v->z;
    *out = result;
}

int Navigate_GoToPointStrafe__FP8NavigateP4VEC4P4VEC2PC14NavigateParamsUi(Navigate *self, VEC4 *pos, VEC2 *facing, const NavigateParams *params, unsigned int flags)
{
    VEC2 target;
    VEC4 dir;
    int last;
    float distance;
    int result;
    float speed;

    last = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self, &target, pos);
    dir.x = target.x - pos->x;
    dir.y = 0.0f;
    dir.z = target.y - pos->z;
    distance = SetLengthXZ(&dir, 1.0f);
    if ((unsigned char)IsZero(facing->x) && (unsigned char)IsZero(facing->y)) {
        facing->x = dir.x;
        facing->y = dir.z;
    }
    GU_AccelDescelFrameCorrect__FPffT0fff(&self->speed, params->speed, &self->speedRate, params->acceleration, params->deceleration, params->maxChange);
    speed = self->speed;
    if (last && distance <= speed + 0.075f) {
        VEC2 old;

        old.x = pos->x;
        old.y = pos->z;
        pos->x = target.x;
        pos->z = target.y;
        ClampToTrigger(self, pos, !(flags & 1));
        if (self->moby != 0 && !(flags & 2)) {
            func_L01_009178(self, &dir, pos, &target, facing);
        }
        if (self->mode != 3 && !(unsigned char)GU_ClampToFloor__FP4VEC3fPfb(pos, 0.2f, 0, 1)) {
            pos->x = old.x;
            pos->z = old.y;
        }
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, pos);
        return 0;
    } else {
        VEC4 old;
        unsigned char moved;
        float floor;

        CopyVec4(&old, pos);
        pos->x += facing->x * speed;
        pos->z += facing->y * speed;
        moved = 0;
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, pos, &moved, 7);
        if (self->mode != 3 && !(unsigned char)GU_ClampToFloor__FP4VEC3fPfb(pos, 0.25f, &floor, 1)) {
            float drop;

            CopyVec4(pos, &old);
            Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, pos);
            drop = pos->y - floor;
            if (self->canFall && drop > 0.0f && drop < params->fallHeight) {
                self->fallSpeed = 0.0f;
                self->mode = 1;
                return 4;
            }
            return 2;
        }
        if (self->moby != 0 && !(flags & 2)) {
            func_L01_009178(self, &dir, pos, &target, facing);
        }
        if (!(flags & 8) && !(unsigned char)IsZero(distance)) {
            VEC2 goal;
            VEC2 level;

            GetXZ(&level, &dir);
            goal = level;
            GU_RotateAboutYSafe__FP4VEC2T0RC4VEC2RC12SpringParams(facing, &self->turnSpeed, &goal, &params->turn);
        }
        if (moved) {
            result = 2;
        } else if (self->canFall && params->field_20 > 0.0f) {
            result = func_L01_0091A0(self, pos, &dir, params, flags);
        } else {
            result = 1;
        }
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, pos);
        return result;
    }
}
