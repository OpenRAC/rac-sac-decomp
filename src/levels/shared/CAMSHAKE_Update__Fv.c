/* CAMSHAKE_Update__Fv -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Advances the camera shake springs: rotates every component of the scaled
 * offset and velocity by one step of the oscillation, stores them unscaled
 * again, resets the scale to one and adds the offset to the camera position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef union SpringVector {
    VEC3 vec;
    float value[3];
} SpringVector;

typedef struct Matrix22 {
    float m[2][2];
} Matrix22;

typedef struct CamShake {
    VEC3 offset;             /* 0x000 */
    VEC3 velocity;           /* 0x00C */
    Matrix22 step;           /* 0x018 */
    char pad_028[0x14C - 0x28];
    float scale;             /* 0x14C */
} CamShake;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 pos;                /* 0x30 */
} MATRIX4;

extern CamShake g_cs;
extern MATRIX4 g_cam_worldMat;
extern void func_L01_017C08(void);

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    float x = s * v->x;
    float y = s * v->y;
    float z = s * v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void AddTo(MATRIX4 *matrix, const VEC3 *v)
{
    VEC4 *out = &matrix->pos;
    float x = out->x + v->x;
    float y = out->y + v->y;
    float z = out->z + v->z;

    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Advance(float *offset, float *velocity, const Matrix22 *step)
{
    float x = *offset;
    float v = *velocity;

    *offset = step->m[0][0] * x + step->m[0][1] * v;
    *velocity = step->m[1][0] * x + step->m[1][1] * v;
}

void CAMSHAKE_Update__Fv(void)
{
    SpringVector offset;
    SpringVector velocity;
    float inverse;
    int i;

    func_L01_017C08();
    inverse = 1.0f / g_cs.scale;
    Scale(&offset.vec, &g_cs.offset, g_cs.scale);
    Scale(&velocity.vec, &g_cs.velocity, g_cs.scale);
    for (i = 0; i < 3; i++)
        Advance(&offset.value[i], &velocity.value[i], &g_cs.step);
    Scale(&g_cs.offset, &offset.vec, inverse);
    Scale(&g_cs.velocity, &velocity.vec, inverse);
    AddTo(&g_cam_worldMat, &g_cs.offset);
    g_cs.scale = 1.0f;
}
