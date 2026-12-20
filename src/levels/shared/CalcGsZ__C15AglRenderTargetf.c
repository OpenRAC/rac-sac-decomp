/* CalcGsZ__C15AglRenderTargetf -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Projects a point at the given depth on the view axis through the matrix kept
 * in the scratchpad and returns its GS depth value in 1/16 units.
 */

struct AglRenderTarget;

extern void _sceVu0RotTransPers__FPfPA3_fT0(float *out, float (*m)[4], float *in);

int CalcGsZ__C15AglRenderTargetf(const struct AglRenderTarget *self, float z)
{
    float in[4];
    float out[4];

    in[0] = 0.0f;
    in[1] = 0.0f;
    in[2] = z;
    in[3] = 1.0f;
    _sceVu0RotTransPers__FPfPA3_fT0(out, (float (*)[4])0x70000130, in);
    return (int)(out[2] * 16.0f);
}
