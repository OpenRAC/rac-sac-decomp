/* CalcBillboardYMtx__C19AglRenderTargetBaseR4AMtxRC4AMtx -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds a rotation about the Y axis from the render target's X/Z
 * components, multiplies it into the input matrix, copies the input's
 * translation row, and returns the output matrix.
 */

extern float atan2f(float y, float x);
extern void MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(void *out, const void *axis, float angle);
extern void *Mul__4AMtxRC4AMtxT1(void *out, const void *a, const void *b);
extern char _10AVec3Const$UNIT_Y[];

typedef unsigned int Row4Copy __attribute__((mode(TI), aligned(16)));

void *CalcBillboardYMtx__C19AglRenderTargetBaseR4AMtxRC4AMtx(void *self, void *out, const void *in)
{
    char *s = (char *)self;
    float local[16];
    float angle;

    angle = atan2f(*(float *)(s + 0x120), *(float *)(s + 0x128));
    MtxFromAxisAngle__5AMathR4AMtxRC5AVec3f(local, _10AVec3Const$UNIT_Y, -angle);
    Mul__4AMtxRC4AMtxT1(out, in, local);
    *(Row4Copy *)((char *)out + 0x30) = *(const Row4Copy *)((const char *)in + 0x30);
    return out;
}
