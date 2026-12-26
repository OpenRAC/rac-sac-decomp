/* _sceVu0RotTransPers__FPiPA3_fPf -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a point by a matrix and divides the first three components of the result
 * by the last one. Those three are converted to fixed point with four fraction bits.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;
typedef struct Fixed4 { int x, y, z, w; } __attribute__((aligned(16))) Fixed4;
typedef struct Matrix { Vector row[4]; } Matrix;

/* A point through a matrix, its first three components divided by the last. The result is in fixed point. */
static __inline__ void EeVu0PerspectiveFixed(Fixed4 *result, const Matrix *matrix, const Vector *point)
{
    __asm__ __volatile__(
        ".set noreorder\n\t"
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0x10(%1)\n\t"
        "lqc2 $vf6,0x20(%1)\n\t"
        "lqc2 $vf7,0x30(%1)\n\t"
        "lqc2 $vf8,0(%2)\n\t"
        "vmulax.xyzw ACC,$vf4,$vf8x\n\t"
        "vmadday.xyzw ACC,$vf5,$vf8y\n\t"
        "vmaddaz.xyzw ACC,$vf6,$vf8z\n\t"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\n\t"
        "vdiv Q,$vf0w,$vf9w\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf9,$vf9,Q\n\t"
        "vftoi4.xyz $vf9,$vf9\n\t"
        "sqc2 $vf9,0(%0)\n\t"
        ".set reorder"
        :
        : "r"(result), "r"(matrix), "r"(point)
        : "memory");
}

void _sceVu0RotTransPers__FPiPA3_fPf(Fixed4 *result, const Matrix *matrix, const Vector *point)
{
    EeVu0PerspectiveFixed(result, matrix, point);
}
