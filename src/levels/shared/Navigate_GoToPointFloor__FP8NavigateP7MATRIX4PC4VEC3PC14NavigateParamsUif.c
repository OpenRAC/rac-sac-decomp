/* Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif -- 1068 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves a matrix by one step over the floor toward the navigator's target,
 * turning it to face the target. Returns 0 on arrival, 1 while moving, 2 when
 * blocked and 4 when the navigator starts to fall.
 */

typedef struct VEC2 { float x, y; } VEC2;
typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 {
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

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
    float turnAngle[1];     /* 0x08 */
    float turnSpeed[1];     /* 0x0C */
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
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *angle, float *speed, const VEC4 *dir, const SpringParams *spring);

static __inline__ float LengthXZ(float x, float z)
{
    return sqrtf(x * x + z * z);
}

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

static __inline__ VEC4 *GetPos(MATRIX4 *m)
{
    return &m->pos;
}

static __inline__ void AddVec3(VEC4 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

int Navigate_GoToPointFloor__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUif(Navigate *self, MATRIX4 *m, const VEC3 *step, const NavigateParams *params, unsigned int flags, float height)
{
    VEC2 target;
    VEC4 dir;
    int last;
    float distance;
    float speed;
    int result;

    last = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self, &target, GetPos(m));
    dir.x = target.x - GetPos(m)->x;
    dir.y = 0.0f;
    dir.z = target.y - GetPos(m)->z;
    distance = LengthXZ(dir.x, dir.z);
    speed = LengthXZ(step->x, step->z);

    if (last && distance <= speed + 0.075f) {
        VEC2 old;

        old.x = GetPos(m)->x;
        old.y = GetPos(m)->z;
        if (!(flags & 0x100)) {
            GetPos(m)->x = target.x;
            GetPos(m)->z = target.y;
        }
        ClampToTrigger(self, GetPos(m), !(flags & 1));
        if (self->mode != 3 && !(unsigned char)GU_ClampToFloor__FP4VEC3fPfb(GetPos(m), 0.2f, 0, 1)) {
            GetPos(m)->x = old.x;
            GetPos(m)->z = old.y;
        }
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, GetPos(m));
        return 0;
    } else {
        VEC4 old;
        unsigned char moved;
        float floor;

        CopyVec4(&old, &m->pos);
        AddVec3(&m->pos, step);
        moved = 0;
        Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self, GetPos(m), &moved, 7);
        if (self->mode != 3 && !(unsigned char)GU_ClampToFloor__FP4VEC3fPfb(GetPos(m), height, &floor, 1)) {
            float drop;

            CopyVec4(GetPos(m), &old);
            Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, GetPos(m));
            drop = m->pos.y - floor;
            if (self->canFall && drop > 0.0f && drop < params->fallHeight) {
                self->fallSpeed = 0.0f;
                self->mode = 1;
                return 4;
            }
            return 2;
        }
        if (!(unsigned char)IsZero(distance)) {
            float scale = 1.0f / distance;

            dir.x *= scale;
            dir.y *= scale;
            dir.z *= scale;
            if (self->moby != 0 && !(flags & 2)) {
                VEC2 facing;

                facing.x = m->forward.x;
                facing.y = m->forward.z;
                func_L01_009178(self, &dir, GetPos(m), &target, &facing);
            }
            if (!(flags & 8)) {
                GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(m, self->turnAngle, self->turnSpeed, &dir, &params->turn);
            }
        }
        if (moved) {
            result = 2;
        } else if (self->canFall && params->field_20 > 0.0f) {
            result = func_L01_0091A0(self, GetPos(m), &dir, params, flags);
        } else {
            result = 1;
        }
        Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, GetPos(m));
        return result;
    }
}
