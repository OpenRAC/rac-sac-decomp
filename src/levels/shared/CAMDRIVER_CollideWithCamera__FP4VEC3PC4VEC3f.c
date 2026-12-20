/* CAMDRIVER_CollideWithCamera__FP4VEC3PC4VEC3f -- 300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Projects a point onto a horizontal circle around the camera driver's
 * centre; returns 1 with the projected point in out when the point lies
 * inside that circle, 0 otherwise.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_003040.c.
 */

typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

extern char D_L01_002D5BA0[];
extern float sqrtf(float);

int CAMDRIVER_CollideWithCamera__FP4VEC3PC4VEC3f(Vec3 *out, const Vec3 *point, float radius)
{
    char *center = D_L01_002D5BA0;
    float point_x = point->x;
    float center_x = *(float *)(center + 0x30);
    float center_z = *(float *)(center + 0x38);
    float point_z = point->z;
    float dx = point_x - center_x;
    float dz = point_z - center_z;
    float limit = radius + *(float *)(center + 0x290);
    float length_squared = dx * dx + dz * dz;

    if (length_squared < limit * limit) {
        if (length_squared < 9.5367431640625e-7f) {
            out->x = point_x;
            out->z = point_z + limit;
        } else {
            float factor = limit * (1.0f / sqrtf(length_squared));
            out->x = center_x + dx * factor;
            out->z = center_z + dz * factor;
        }
        out->y = point->y;
        return 1;
    }
    return 0;
}
