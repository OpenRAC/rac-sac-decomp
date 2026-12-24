/* MU_RandPointInSphere__FP4VEC3ff -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random direction and a random distance from the centre, the root of
 * a random number between the two limits.
 */

#define PI 3.14159274f
#define RAND_TO_UNIT 4.65661287e-10f
#define RAND_TO_ANGLE 2.92583624e-09f

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

void MU_RandPointInSphere__FP4VEC3ff(VEC3 *out, float minSquared, float maxSquared)
{
    float heightRand = (float)rand();
    float angleRand = (float)rand();
    float radiusRand = (float)rand();
    float z = heightRand * (2.0f * RAND_TO_UNIT) + -1.0f;
    float angle = angleRand * RAND_TO_ANGLE + -PI;
    float radiusSquared = minSquared + (maxSquared - minSquared) * RAND_TO_UNIT * radiusRand;
    float radius;
    float x;
    float y;
    float c;
    float s;
    float ring;

    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f)
        s = -s;
    ring = sqrtf(1.0f - z * z);
    x = c * ring;
    y = s * ring;
    radius = sqrtf(radiusSquared);
    out->x = x * radius;
    out->y = y * radius;
    out->z = z * radius;
}
