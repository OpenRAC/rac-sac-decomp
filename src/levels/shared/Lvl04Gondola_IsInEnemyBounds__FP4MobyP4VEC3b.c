/* Lvl04Gondola_IsInEnemyBounds__FP4MobyP4VEC3b -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether a point lies within the floor of the gondola; if asked, moves a
 * point outside back to the nearest edge.
 */

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    VEC4 right;           /* 0x00 */
    VEC4 forward;         /* 0x10 */
    VEC4 up;              /* 0x20 */
    VEC3 pos;             /* 0x30 */
    float pos_w;          /* 0x3C */
    void *type;           /* 0x40 */
    unsigned char form;   /* 0x44 */
    unsigned char mode;   /* 0x45 */
    char pad_46[0xE];
    void *params;         /* 0x54 */
    void *state;          /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;   /* 0x64 */
    char pad_68[0x18];
} Moby;

typedef struct {
    VEC4 row[4];
} MATRIX4;

extern void VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(MATRIX4 *out, const void *in, int hint);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(void *out, const void *m, const void *v);

int Lvl04Gondola_IsInEnemyBounds__FP4MobyP4VEC3b(Moby *self, VEC3 *position, int clamp)
{
    MATRIX4 inverse;
    VEC4 local;
    int inside;

    VEC_InvertMat4x3__FP7MATRIX4PC7MATRIX419HintOrthonormalEnum(&inverse, self, 0);
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &inverse, position);
    inside = 1;
    if (local.x < -2.492f) {
        local.x = -2.492f;
        inside = 0;
    } else if (local.x > 2.492f) {
        local.x = 2.492f;
        inside = 0;
    }
    if (local.z < -6.131f) {
        local.z = -6.131f;
        inside = 0;
    } else if (local.z > 6.131f) {
        local.z = 6.131f;
        inside = 0;
    }
    if (!inside) {
        if (clamp) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(position, self, &local);
        }
        return 0;
    }
    return 1;
}
