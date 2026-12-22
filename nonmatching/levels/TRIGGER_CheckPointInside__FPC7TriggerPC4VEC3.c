/* TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3 -- 388 bytes. LEVEL1.REL:0x0683D8 (30 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * 0x068544 (388 bytes linked)
 *
 * Ported from src/levels/shared/LEVEL_01_084708.c; the two bodies are
 * identical byte for byte.
 *
 * Reopen by recovering the source form of the body: the port keeps the
 * donor's order of the data references and the donor's types, and the retail
 * body differs there.
 */

typedef struct {
    float x;
    float y;
    float z;
} Vec3;

typedef struct {
    float m[16];
} Mat4;

typedef struct TriggerVolume {
    char pad00[0x44];
    Mat4 worldToLocal;
    char pad84[4];
    unsigned char shape;
} Volume;

extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(Vec3 *out, const Mat4 *matrix, const Vec3 *point);

int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Volume *volume, const float *point)
{
    Vec3 local;

    VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&local, &volume->worldToLocal, (const Vec3 *)point);
    switch (volume->shape) {
    case 0:
        return -1.0f <= local.x && local.x <= 1.0f
            && -1.0f <= local.y && local.y <= 1.0f
            && -1.0f <= local.z && local.z <= 1.0f;
    case 1:
        return local.x * local.x + local.y * local.y + local.z * local.z <= 1.0f;
    case 2:
        return -1.0f <= local.y && local.y <= 1.0f
            && local.x * local.x + local.z * local.z <= 1.0f;
    }
    return 0;
}
