/* CAMERA_SetFovX__Ff -- 272 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the horizontal field of view and, when it changed, the sine, cosine and
 * tangent of its half angle.
 */

extern float D_FE_0013F638;
extern float D_FE_0013F644;
extern float D_FE_0013F648;
extern float D_FE_0013F64C;
extern float cosf(float x);
extern float sqrtf(float x);

static __inline__ float Abs(float x)
{
    return __builtin_fabsf(x);
}

static __inline__ int IsEqual(float a, float b, float epsilon)
{
    return Abs(a - b) <= epsilon;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void SinCos(float angle, float *sine, float *cosine)
{
    float c = cosf(angle);
    float s = Sqrt(1.0f - c * c);

    if (angle < 0.0f)
        s = -s;
    *sine = s;
    *cosine = c;
}

void CAMERA_SetFovX__Ff(float fov)
{
    unsigned char same = IsEqual(fov, D_FE_0013F638, 0.00001f);

    if (!same) {
        float s;
        float c;

        SinCos(fov * 0.5f, &s, &c);
        D_FE_0013F64C = s / c;
        D_FE_0013F648 = s;
        D_FE_0013F644 = c;
    }
    D_FE_0013F638 = fov;
}
