/* func_L01_00CE18 -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the camera's focus along its blend, then works out how fast the focus
 * moved in this frame, how much of that is not explained by the ground it
 * stands on, and the speed of that part across the camera's up axis.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct CameraDriver {
    char pad_000[0x60];
    VEC3 up;                        /* 0x060 */
    char pad_06C[0x100];
    VEC3 focus;                     /* 0x16C */
    VEC3 blendStart;                /* 0x178 */
    VEC3 blendEnd;                  /* 0x184 */
    float blend;                    /* 0x190 */
    float blendRate;                /* 0x194 */
    VEC3 previousFocus;             /* 0x198 */
    VEC3 groundMotion;              /* 0x1A4 */
    VEC3 motion;                    /* 0x1B0 */
    VEC3 ownMotion;                 /* 0x1BC */
    VEC3 flatMotion;                /* 0x1C8 */
    float speed;                    /* 0x1D4 */
} CameraDriver;

extern CameraDriver D_L01_002D5BA0;
extern float sqrtf(float x);
extern void func_L01_011120(float height);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    *out = *in;
}

static __inline__ void Lerp(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void RemoveAlong(VEC3 *out, const VEC3 *v, const VEC3 *axis)
{
    float along = v->x * axis->x + v->y * axis->y + v->z * axis->z;

    out->x = v->x - axis->x * along;
    out->y = v->y - axis->y * along;
    out->z = v->z - axis->z * along;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_L01_00CE18(void)
{
    VEC3 old;
    float blend;

    Copy(&D_L01_002D5BA0.previousFocus, &D_L01_002D5BA0.focus);
    old = D_L01_002D5BA0.focus;
    blend = D_L01_002D5BA0.blend + D_L01_002D5BA0.blendRate;
    D_L01_002D5BA0.blend = blend;
    if (blend >= 1.0f) {
        D_L01_002D5BA0.blend = 1.0f;
        Copy(&D_L01_002D5BA0.focus, &D_L01_002D5BA0.blendEnd);
    } else {
        Lerp(&D_L01_002D5BA0.focus, &D_L01_002D5BA0.blendStart, &D_L01_002D5BA0.blendEnd, blend);
    }
    Subtract(&D_L01_002D5BA0.motion, &D_L01_002D5BA0.focus, &old);
    Subtract(&D_L01_002D5BA0.ownMotion, &D_L01_002D5BA0.motion, &D_L01_002D5BA0.groundMotion);
    RemoveAlong(&D_L01_002D5BA0.flatMotion, &D_L01_002D5BA0.ownMotion, &D_L01_002D5BA0.up);
    D_L01_002D5BA0.speed = Length(&D_L01_002D5BA0.flatMotion);
    if (D_L01_002D5BA0.groundMotion.y != 0.0f)
        func_L01_011120(D_L01_002D5BA0.groundMotion.y);
}
