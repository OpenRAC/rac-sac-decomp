/* MU_EstParabolaArcLength__FPC4VEC3T0fff -- 508 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Estimates the length of a parabolic path between two times by adding up
 * chords of one time step, the last one in proportion.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern float sqrtf(float x);

float MU_EstParabolaArcLength__FPC4VEC3T0fff(
    const VEC3 *velocity, const VEC3 *acceleration, float start, float end, float step)
{
    float length = 0.0f;
    float vx = velocity->x;
    float vy = velocity->y;
    float vz = velocity->z;
    float ax = acceleration->x * 0.5f;
    float ay = acceleration->y * 0.5f;
    float az = acceleration->z * 0.5f;
    float t = start;
    float tt = t * t;
    float px = vx * t + ax * tt;
    float py = vy * t + ay * tt;
    float pz = vz * t + az * tt;

    t += step;
    tt = t * t;
    while (!(t > end)) {
        float x = vx * t + ax * tt;
        float y = vy * t + ay * tt;
        float z = vz * t + az * tt;

        length += sqrtf((x - px) * (x - px) + (y - py) * (y - py) + (z - pz) * (z - pz));
        px = x;
        py = y;
        pz = z;
        t += step;
        tt = t * t;
    }
    {
        float part = (t - end) / step;
        float dx = vx * t + ax * tt - px;
        float dy = vy * t + ay * tt - py;
        float dz = vz * t + az * tt - pz;

        return length + sqrtf(dx * dx + dy * dy + dz * dz) * part;
    }
}
