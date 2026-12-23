/* MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff -- 448 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a unit vector whose cosine with the input axis is the third
 * argument, turned around that axis by the angle in the fourth argument. The
 * sine is taken from the cosine with its sign following the angle. It uses
 * the X and Z components of the axis to build the perpendicular part, or the
 * Y and Z components when that sum of squares is below about 2.4e-7.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/shared/LEVEL_01_121A28.c.
 */

extern float cosf(float x);
extern float sqrtf(float x);

void MU_RotateDirectionVec3__FP4VEC3PC4VEC3ff(float *out, float *v, float a, float b)
{
    float c;
    float s;
    float x;
    float y;
    float z;
    float t;
    float dx;
    float dy;
    float dz;
    float r;
    float square;

    c = cosf(b);
    square = 1.0f - c * c;
    s = sqrtf(square);
    if (b < 0.0f) {
        s = -s;
    }
    x = v[0];
    y = v[1];
    z = v[2];
    t = x * x + z * z;
    if (t > 9.5367431640625e-07f) {
        dx = s * x * y - c * z;
        dy = -s * t;
        dz = s * y * z + c * x;
    } else {
        t = y * y + z * z;
        dx = c * t;
        dy = s * z - c * x * y;
        dz = -s * y - c * x * z;
    }
    square = (1.0f - a * a) / t;
    r = sqrtf(square);
    out[0] = dx * r + a * x;
    out[1] = dy * r + a * y;
    out[2] = dz * r + a * z;
}
