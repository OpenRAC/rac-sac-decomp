/* IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f -- 964 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reads the hip bone of a leg into world space: its joint positions, its matrix
 * and the inverse of its rotation.
 * The retail code also copies the hip position to a local at the end and never
 * reads it; the copy is kept.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct MATRIX4 {
    VEC4 row[3];                /* 0x00 */
    VEC4 pos;                   /* 0x30 */
} MATRIX4;

typedef struct Moby Moby;

typedef struct IKLEG_State {
    unsigned int bone;          /* 0x00 */
    char pad_04[0x5C];
    VEC3 hip;                   /* 0x60 */
    VEC3 hipLocal;              /* 0x6C */
    char pad_78[0x14];
    MATRIX4 hipMatrix;          /* 0x8C */
    MATRIX3 hipInverse;         /* 0xCC */
    unsigned char active;       /* 0xF0 */
    char pad_F1[0x33];
    unsigned char enabled;      /* 0x124 */
} IKLEG_State;

extern float sqrtf(float x);
extern MATRIX4 *ANIM_GetBoneMatrix__FPC4MobyUib(const Moby *moby, unsigned int bone, int local);
extern void VEC_SetVec3__FP4VEC3fff(VEC3 *v, float x, float y, float z);
extern void VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(MATRIX4 *out, const MATRIX4 *a, const MATRIX4 *b);
extern void VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(MATRIX3 *out, const MATRIX4 *m);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Normalize(VEC4 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(lengthSquared < 9.53674316e-07f)) {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        v->x *= scale;
        v->y *= scale;
        v->z *= scale;
    }
}

void IKLEG_ReadJointPositions__FP11IKLEG_StateP4MobyfP7MATRIX4f(IKLEG_State *leg, Moby *moby, float scale,
                                                              MATRIX4 *world, float heightOffset)
{
    if (leg->active && leg->enabled) {
        MATRIX4 m;
        VEC3 hip;

        m = *ANIM_GetBoneMatrix__FPC4MobyUib(moby, leg->bone, 1);
        m.pos.x *= scale;
        m.pos.y *= scale;
        m.pos.z *= scale;
        VEC_SetVec3__FP4VEC3fff(&leg->hipLocal, m.pos.x, m.pos.y, m.pos.z);
        VEC_MultiplyMatrix4__FP7MATRIX4PC7MATRIX4T1(&leg->hipMatrix, &m, world);
        leg->hipMatrix.pos.y += heightOffset;
        VEC_SetVec3__FP4VEC3fff(&leg->hip, leg->hipMatrix.pos.x, leg->hipMatrix.pos.y, leg->hipMatrix.pos.z);
        m = leg->hipMatrix;
        Normalize(&m.row[0]);
        Normalize(&m.row[1]);
        Normalize(&m.row[2]);
        VEC_TransposeMat4ToMat3__FP7MATRIX3PC7MATRIX4(&leg->hipInverse, &m);
        Copy(&hip, &leg->hip);
    }
}
