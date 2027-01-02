/* Lvl05CardGameController_TableCamRotateTo__Ff -- 556 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Turns the table camera toward an angle around the table with a critically damped spring,
 * the shorter way round, and keeps the camera where it stands.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;     /* 0x00 */
    VEC4 up;        /* 0x10 */
    VEC4 fwd;       /* 0x20 */
    VEC4 pos;       /* 0x30 */
} MATRIX4;

#define PI 3.14159265f
#define TWO_PI 6.28318531f

typedef struct Moby Moby;

typedef struct CardGameParams {
    char pad_00[8];
    Moby *tableCam;         /* 0x08 */
} CardGameParams;

typedef struct CardGameVars {
    char pad_00[8];
    float camAngle;         /* 0x08 */
    float camSpeed;         /* 0x0C */
    char pad_10[0x169];
    unsigned char slowCam;  /* 0x179 */
} CardGameVars;

struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x14];
    CardGameParams *params; /* 0x54 */
    CardGameVars *vars;     /* 0x58 */
};

extern Moby *D_L15_0025A1F4;

extern float expf(float x);
extern void VEC_rotateMatrix4AroundY__FP7MATRIX4f(MATRIX4 *m, float angle);

static __inline__ int NearlyEqual(float a, float b)
{
    return __builtin_fabsf(a - b) <= 0.00001f;
}

static __inline__ void VEC3_Copy(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void MATRIX4_ResetW(MATRIX4 *m)
{
    m->right.w = 0.0f;
    m->up.w = 0.0f;
    m->fwd.w = 0.0f;
    m->pos.w = 1.0f;
}

static __inline__ float WrapAngle(float angle)
{
    if (angle > PI)
        angle -= TWO_PI;
    else if (angle < -PI)
        angle += TWO_PI;
    return angle;
}

static __inline__ void SpringAngle(float *angle, float *speed, float target, float step, float decay)
{
    float offset = WrapAngle(*angle - target);
    float velocity = (*speed + offset * step) * decay;

    offset = velocity + offset * decay;
    *speed = velocity - offset * step;
    *angle = WrapAngle(offset + target);
}

void Lvl05CardGameController_TableCamRotateTo__Ff(float angle)
{
    CardGameVars *vars = D_L15_0025A1F4->vars;
    CardGameParams *params = D_L15_0025A1F4->params;

    unsigned char arrived = NearlyEqual(vars->camAngle, angle);

    if (!arrived) {
        VEC3 pos;
        float oldAngle;
        float rate = 4.0f;
        float step;
        float decay;

        VEC3_Copy(&pos, (VEC3 *)&params->tableCam->matrix.pos);
        oldAngle = vars->camAngle;
        if (vars->slowCam)
            rate = 2.25f;
        step = rate * (1.0f / 25.0f);
        decay = expf(-step);
        SpringAngle(&vars->camAngle, &vars->camSpeed, angle, step, decay);
        VEC_rotateMatrix4AroundY__FP7MATRIX4f(&params->tableCam->matrix, vars->camAngle - oldAngle);
        VEC3_Copy((VEC3 *)&params->tableCam->matrix.pos, &pos);
        MATRIX4_ResetW(&params->tableCam->matrix);
    }
}
