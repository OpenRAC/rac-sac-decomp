/* CorrectEndianAllColTriangle__FP15ColFileTriangleUi -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Byte-swaps every triangle of a collision file.
 */

typedef struct ColFileTriangle {
    char pad_00[0x4C];
} ColFileTriangle;

extern void CorrectEndianColFileTriangle__FR15ColFileTriangle(ColFileTriangle *triangle);

void CorrectEndianAllColTriangle__FP15ColFileTriangleUi(ColFileTriangle *triangles, unsigned int count)
{
    unsigned int i;

    for (i = 0; i < count; i++)
        CorrectEndianColFileTriangle__FR15ColFileTriangle(&triangles[i]);
}
