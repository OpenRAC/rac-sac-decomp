/* GetAABBFromParabola__FP4VEC3T0PC4VEC3N22ff -- 504 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the minimum and maximum corners to the box around a sphere at the
 * start position. Positions follow p + v*t + a*t*t/2.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_11EE78.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

extern void MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(Vec3 *minimum, Vec3 *maximum, const Vec3 *center, float radius);

void GetAABBFromParabola__FP4VEC3T0PC4VEC3N22ff(Vec3 *minimum, Vec3 *maximum, const Vec3 *position,
                 const Vec3 *velocity, const Vec3 *acceleration, float radius, float duration)
{
    float px = position->x, py = position->y, pz = position->z;
    float vx = velocity->x, vy = velocity->y, vz = velocity->z;
    float ax = acceleration->x, ay = acceleration->y, az = acceleration->z;
    Vec3 point;
    float t = -(vx * ax + vy * ay + vz * az) /
               (ax * ax + ay * ay + az * az);

    minimum->x = position->x - radius;
    minimum->y = position->y - radius;
    minimum->z = position->z - radius;
    maximum->x = position->x + radius;
    maximum->y = position->y + radius;
    maximum->z = position->z + radius;
    if (0.0f < t && t < duration) {
        float half_t2 = t * 0.5f * t;
        point.x = px + vx * t + ax * half_t2;
        point.y = py + vy * t + ay * half_t2;
        point.z = pz + vz * t + az * half_t2;
        MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(minimum, maximum, &point, radius);
    }
    {
        float half_t2 = duration * 0.5f * duration;
        point.x = px + vx * duration + ax * half_t2;
        point.y = py + vy * duration + ay * half_t2;
        point.z = pz + vz * duration + az * half_t2;
        MergeAABBWithSphere__FP4VEC3T0PC4VEC3f(minimum, maximum, &point, radius);
    }
}
