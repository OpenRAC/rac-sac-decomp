/* ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f -- 664 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Turns the bee toward a point and moves it forward, at the given speed or, without one,
 * at a speed that depends on the distance left. Returns the distance to the point.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct SpringParams {
    float field_00;
    float field_04;
    float field_08;
    float field_0C;
} SpringParams;

typedef struct BeeVars {
    char pad_00[0xC];
    VEC3 turnSpeed;                 /* 0x0C */
    char pad_18[0x34];
    float speed;                    /* 0x4C */
    char pad_50[8];
    unsigned int targetType;        /* 0x58 */
    float scale;                    /* 0x5C */
    char pad_60[0x50];
    int kind;                       /* 0xB0 */
} BeeVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    BeeVars *vars;                  /* 0x58 */
} Moby;

extern const float D_L03_002D6F00[];
extern const SpringParams D_L03_002D6F40;
extern const SpringParams D_L03_002D6F50;
extern const SpringParams D_L03_002D6F60;
extern const VEC3 G_UpVector;

extern float sqrtf(float x);
extern void PROFILER_BeginBlock__FPCcUi(const char *name, unsigned int id);
extern void PROFILER_EndBlock__FPCc(const char *name);
extern void GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(MATRIX4 *matrix, VEC3 *speed,
    const VEC4 *forward, const SpringParams *spring, const VEC4 *up);
extern void ExplosiveBee_ScaleBee__FP4Mobyf(Moby *moby, float scale);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Normalize(VEC3 *v)
{
    float sum = v->x * v->x + v->y * v->y + v->z * v->z;
    float len;
    float inv;

    if (sum < 9.5367431640625e-07f)
        return 0.0f;
    len = sqrtf(sum);
    inv = 1.0f / len;
    v->x *= inv;
    v->y *= inv;
    v->z *= inv;
    return len;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

float ExplosiveBee_FlyToPoint__FP4MobyPC4VEC3f(Moby *self, const VEC3 *target, float speed)
{
    BeeVars *vars = self->vars;
    VEC4 dir;
    float distance;

    PROFILER_BeginBlock__FPCcUi("EXPLOSIVEBEE_FlyToPoint", 1);
    Sub((VEC3 *)&dir, target, (VEC3 *)&self->matrix.row[3]);
    distance = Normalize((VEC3 *)&dir);

    if (speed > 0.0f) {
        vars->speed = speed;
    } else {
        float reach = D_L03_002D6F00[vars->targetType];

        if (distance > reach + 0.5f) {
            vars->speed = (distance - reach) * 0.5f;
            if (vars->speed > 0.5f)
                vars->speed = 0.5f;
        } else {
            vars->speed = 0.1f;
        }
    }

    if (vars->kind == 2) {
        GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(&self->matrix, &vars->turnSpeed, &dir,
            &D_L03_002D6F60, (const VEC4 *)&G_UpVector);
    } else if (vars->speed > 0.1f) {
        GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(&self->matrix, &vars->turnSpeed, &dir,
            &D_L03_002D6F50, (const VEC4 *)&G_UpVector);
    } else {
        GU_Rotate__FP7MATRIX4P4VEC3RC4VEC4RC12SpringParamsT2(&self->matrix, &vars->turnSpeed, &dir,
            &D_L03_002D6F40, (const VEC4 *)&G_UpVector);
    }

    AddScaled((VEC3 *)&self->matrix.row[3], (VEC3 *)&self->matrix.row[2], vars->speed);
    ExplosiveBee_ScaleBee__FP4Mobyf(self, vars->scale);
    PROFILER_EndBlock__FPCc("EXPLOSIVEBEE_FlyToPoint");
    return distance;
}
