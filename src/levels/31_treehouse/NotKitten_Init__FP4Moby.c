struct Moby;
struct Matrix4;

extern float MOBY_GetMeshRadius__FPC4Moby(const struct Moby *moby);
extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(
    int operation, struct Matrix4 *matrix, float x, float y, float z);

int NotKitten_Init__FP4Moby(struct Moby *moby)
{
    float scale = 0.25f / MOBY_GetMeshRadius__FPC4Moby(moby);

    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (struct Matrix4 *)moby, scale, scale, scale);
    return 1;
}
