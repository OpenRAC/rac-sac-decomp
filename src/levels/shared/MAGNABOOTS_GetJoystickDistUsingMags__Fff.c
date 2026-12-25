/* MAGNABOOTS_GetJoystickDistUsingMags__Fff -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how far the stick is pushed, at most 1.
 */

extern float sqrtf(float x);

static __inline__ const float *Min(const float *a, const float *b)
{
    return *a < *b ? a : b;
}

float MAGNABOOTS_GetJoystickDistUsingMags__Fff(float x, float y)
{
    float dist;
    float limit;

    if (x == 0.0f && y == 0.0f) {
        return 0.0f;
    }
    dist = sqrtf(x * x + y * y);
    limit = 1.0f;
    return *Min(&dist, &limit);
}
