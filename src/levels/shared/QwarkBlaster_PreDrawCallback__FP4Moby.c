/* Forward the operation to the existing handler. */

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int, void *, float, float, float);

void QwarkBlaster_PreDrawCallback__FP4Moby(unsigned char *argument1)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, argument1, 0.5, 0.5, 0.5);
}
