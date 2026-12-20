/* GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the arc tangent of two dot products of a direction vector with
 * two basis rows stored in the player object.
 */

/* Adapted from rac5-sm-decomp src/levels/10_quodrona/LEVEL_10_173C48.c. */

typedef struct GiantClankPlayer GiantClankPlayer;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float atan2f(float y, float x);

float GCP_GetYawFromDirection__FPC16GiantClankPlayerPC4VEC3(const GiantClankPlayer *self, const VEC3 *v)
{
    const float *r1;
    const float *r2;
    float y;
    float x;

    r1 = (const float *)((const char *)self + 0xAB4);
    r2 = (const float *)((const char *)self + 0xACC);
    x = v->x * r1[0] + v->y * r1[1] + v->z * r1[2];
    y = v->x * r2[0] + v->y * r2[1] + v->z * r2[2];
    return atan2f(y, x);
}
