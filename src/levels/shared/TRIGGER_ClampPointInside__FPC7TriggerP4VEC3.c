/* TRIGGER_ClampPointInside__FPC7TriggerP4VEC3 -- 696 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_084890.c (commit 3470a58cb).
 */

extern float sqrtf(float);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(float *out, void *m, float *src);

struct Volume084890 {
    unsigned char pad00[0x4];
    unsigned char m04[0x40];
    unsigned char m44[0x44];
    unsigned char type;
};

int TRIGGER_ClampPointInside__FPC7TriggerP4VEC3(struct Volume084890 *vol, float *pos)
{
    float v[3];
    int inside;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(v, vol->m44, pos);
    inside = 1;
    switch (vol->type) {
    case 0:
        if (v[0] < -1.0f) {
            v[0] = -1.0f;
            inside = 0;
        } else if (v[0] > 1.0f) {
            v[0] = 1.0f;
            inside = 0;
        }
        if (v[1] < -1.0f) {
            v[1] = -1.0f;
            inside = 0;
        } else if (v[1] > 1.0f) {
            v[1] = 1.0f;
            inside = 0;
        }
        if (v[2] < -1.0f) {
            v[2] = -1.0f;
            inside = 0;
        } else if (v[2] > 1.0f) {
            v[2] = 1.0f;
            inside = 0;
        }
        break;
    case 1:
        {
            float d2 = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
            if (d2 > 1.0f) {
                float inv = 1.0f / sqrtf(d2);
                v[0] *= inv;
                v[1] *= inv;
                v[2] *= inv;
                inside = 0;
            }
        }
        break;
    case 2:
        if (v[1] < -1.0f) {
            v[1] = -1.0f;
            inside = 0;
        } else if (v[1] > 1.0f) {
            v[1] = 1.0f;
            inside = 0;
        }
        {
            float d2 = v[0] * v[0] + v[2] * v[2];
            if (d2 > 1.0f) {
                float inv = 1.0f / sqrtf(d2);
                v[0] *= inv;
                v[2] *= inv;
                inside = 0;
            }
        }
        break;
    default:
        return 0;
    }

    if (inside) {
        return 1;
    }
    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(pos, vol->m04, v);
    return 0;
}
