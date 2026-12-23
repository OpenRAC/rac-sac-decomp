/* PirateCannon_GetIdleTargetPos__FP4MobyP4VEC3 -- 480 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random direction on the upper half of a sphere, scales it by a
 * random length between two limits and writes the point offset from the
 * moby's position.
 *
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/ExplosiveBee_RandPosInSphere__FP4VEC3PC4VEC3f.c.
 */
typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;           /* 0x30 */
} Moby;

extern float D_L23_00244310[2];

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void PirateCannon_GetIdleTargetPos__FP4MobyP4VEC3(Moby *self, VEC3 *out)
{
    const VEC3 *center;
    float phi;
    float c;
    float s;
    float t;
    float y;
    float sign;
    float lo;
    float span;
    float k;

    out->z = (float)rand() * 9.313225746154785e-10f - 1.0f;
    phi = (float)rand() * 2.925836239953128e-09f - 3.1415927410125732f;
    c = cosf(phi);
    s = sqrtf(1.0f - c * c);
    if (phi < 0.0f) s = -s;
    t = sqrtf(1.0f - out->z * out->z);
    y = s * t;
    out->y = y;
    out->x = c * t;
    sign = (y < 0.0f) ? -1.0f : 1.0f;
    out->y = y * sign;
    lo = D_L23_00244310[0];
    span = D_L23_00244310[1] - lo;
    k = lo + span * ((float)rand() * 4.656612873077393e-10f);
    center = &self->pos;
    out->x = center->x + out->x * k;
    out->y = center->y + out->y * k;
    out->z = center->z + out->z * k;
}
