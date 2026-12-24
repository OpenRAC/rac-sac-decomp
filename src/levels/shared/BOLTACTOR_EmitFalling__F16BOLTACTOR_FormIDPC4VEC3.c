/* BOLTACTOR_EmitFalling__F16BOLTACTOR_FormIDPC4VEC3 -- 292 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits a bolt of the given form at a position, without velocity and turned
 * to a random heading, so that it simply falls.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX3 {
    VEC3 up;                    /* 0x00 */
    VEC3 left;                  /* 0x0C */
    VEC3 forward;               /* 0x18 */
} MATRIX3;

extern VEC3 g_zeroVec3;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC3 *up, VEC3 *left, const VEC3 *forward);
extern void BOLTACTOR_Emit__F16BOLTACTOR_FormIDPC4VEC3N41(int form, const VEC3 *pos, const VEC3 *velocity, const VEC3 *up, const VEC3 *left, const VEC3 *forward);

static __inline__ float RandRange(float lo, float hi)
{
    float d;

    d = hi - lo;
    return (float)rand() * 4.656613e-10f * d + lo;
}

static __inline__ void CopyVec3(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

/* Builds the basis whose forward axis is the given unit vector. */
static __inline__ void LookAt(MATRIX3 *m, const VEC3 *forward)
{
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&m->up, &m->left, forward);
    CopyVec3(&m->forward, forward);
}

void BOLTACTOR_EmitFalling__F16BOLTACTOR_FormIDPC4VEC3(int form, const VEC3 *pos)
{
    VEC3 forward;
    MATRIX3 basis;
    float angle, s, c;

    angle = RandRange(-3.1415927f, 3.1415927f);
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    forward.x = s;
    forward.z = c;
    forward.y = 0.0f;
    LookAt(&basis, &forward);
    BOLTACTOR_Emit__F16BOLTACTOR_FormIDPC4VEC3N41(form, pos, &g_zeroVec3, &basis.up, &basis.left, &basis.forward);
}
