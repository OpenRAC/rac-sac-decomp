/* VEC_MatToYawPitchRoll__FPfN20PC4VEC3N23 -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Derives yaw, pitch and roll angles from three vectors: yaw from the first
 * and third components of the third vector, pitch from the second component
 * of the third vector, and roll from the second components of the first two.
 */

struct VEC3 {
    float x;    /* 0x00 */
    float y;    /* 0x04 */
    float z;    /* 0x08 */
};

extern float atan2f(float y, float x);
extern float asinf(float x);

void VEC_MatToYawPitchRoll__FPfN20PC4VEC3N23(float *yaw, float *pitch, float *roll, const struct VEC3 *a,
                                             const struct VEC3 *b, const struct VEC3 *c)
{
    float yawAngle;
    float pitchAngle;
    float rollAngle;

    yawAngle = atan2f(c->x, c->z);
    pitchAngle = -asinf(c->y);
    rollAngle = atan2f(a->y, b->y);
    *yaw = yawAngle;
    *pitch = pitchAngle;
    *roll = rollAngle;
}
