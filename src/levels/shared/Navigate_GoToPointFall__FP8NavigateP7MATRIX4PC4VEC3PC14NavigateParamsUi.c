/* Navigate_GoToPointFall__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUi -- 720 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an object one step toward its navigation target, turns it toward its
 * direction of travel and lets it fall. Returns 5 when it settles on the
 * floor and 4 while it is still falling.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_030518.c.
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

typedef struct MATRIX4 {
    VEC4 row[3];    /* 0x00 */
    VEC4 pos;       /* 0x30 */
} MATRIX4;

typedef struct Navigate {
    char pad_00[8];
    float turnRateX;        /* 0x08 */
    float turnRateZ;        /* 0x0C */
    void *trigger;          /* 0x10 */
    char pad_14[4];
    void *avoid;            /* 0x18 */
    char pad_1C[8];
    float fallSpeed;        /* 0x24 */
    char pad_28[9];
    unsigned char falling;  /* 0x31 */
} Navigate;

typedef struct NavigateParams {
    char pad_00[0xC];
    float spring[4];    /* 0x0C */
    float gravity;      /* 0x1C */
} NavigateParams;

extern float sqrtf(float x);
extern int Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(Navigate *self, VEC2 *target, const VEC4 *pos);
extern int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(const void *trigger, VEC4 *point);
extern void func_L01_009178(Navigate *self, VEC3 *dir, VEC4 *pos, VEC2 *target, VEC2 *forward);
extern void GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(MATRIX4 *m, float *rateX, float *rateZ, const VEC3 *dir, const float *spring);
extern int COL_FindClosestFloorTriangle__FRC4VEC3Pf(const VEC4 *pos, float *distance);
extern void Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(Navigate *self, VEC4 *pos);

static __inline__ void Add(VEC4 *out, const VEC3 *a)
{
    out->x += a->x;
    out->y += a->y;
    out->z += a->z;
}

static __inline__ void SetFlat(VEC4 *out, const VEC2 *a)
{
    out->x = a->x;
    out->z = a->y;
}

static __inline__ void GetFlat(VEC2 *out, const VEC4 *a)
{
    out->x = a->x;
    out->y = a->z;
}

static __inline__ float LengthFlat(const VEC3 *a)
{
    return sqrtf(a->x * a->x + a->z * a->z);
}

static __inline__ void DeltaFlat(VEC3 *out, const VEC2 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->z = a->y - b->z;
    out->y = 0.0f;
}

static __inline__ int KeepsInside(unsigned int flags)
{
    return (flags & 1) == 0;
}

static __inline__ int IsNearZero(float value)
{
    return __builtin_fabsf(value) <= 9.9999997e-06f;
}

int Navigate_GoToPointFall__FP8NavigateP7MATRIX4PC4VEC3PC14NavigateParamsUi(Navigate *self, MATRIX4 *m, const VEC3 *velocity, const NavigateParams *params, unsigned int flags)
{
    VEC2 target;
    VEC3 dir;
    VEC2 forward;
    float distance;
    float length;
    float step;
    float inv;
    int last;
    int floor;
    int result;

    last = Navigate_GetTarget__FP8NavigateP4VEC2PC4VEC4(self, &target, &m->pos);
    DeltaFlat(&dir, &target, &m->pos);
    length = LengthFlat(&dir);
    step = LengthFlat(velocity);
    if (last && length <= step) {
        SetFlat(&m->pos, &target);
    } else {
        Add(&m->pos, velocity);
        if (self->trigger != 0 && KeepsInside(flags))
            TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(self->trigger, &m->pos);
        if (self->avoid != 0 && (flags & 2) == 0) {
            GetFlat(&forward, &m->row[2]);
            func_L01_009178(self, &dir, &m->pos, &target, &forward);
        }
        if ((flags & 8) == 0 && !(unsigned char)IsNearZero(length)) {
            inv = 1.0f / length;
            dir.x *= inv;
            dir.y *= inv;
            dir.z *= inv;
            GU_RotateAboutYSafe__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(m, &self->turnRateX, &self->turnRateZ, &dir, params->spring);
        }
    }
    floor = COL_FindClosestFloorTriangle__FRC4VEC3Pf(&m->pos, &distance);
    if (floor != -1 && distance <= -self->fallSpeed) {
        m->pos.y -= distance;
        self->falling = 0;
        result = 5;
    } else {
        m->pos.y += self->fallSpeed;
        self->fallSpeed -= params->gravity;
        result = 4;
    }
    Navigate_UpdateOwnerPos__FP8NavigateP4VEC4(self, &m->pos);
    return result;
}
