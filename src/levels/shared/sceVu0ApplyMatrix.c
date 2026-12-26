/* sceVu0ApplyMatrix -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies a vector by a matrix.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;
typedef struct Matrix { Vector row[4]; } Matrix;

/* A vector through a matrix. */
static __inline__ void EeVu0ApplyMatrix(Vector *result, const Matrix *matrix, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0x10(%1)\n\t"
        "lqc2 $vf6,0x20(%1)\n\t"
        "lqc2 $vf7,0x30(%1)\n\t"
        "lqc2 $vf8,0(%2)\n\t"
        "vmulax.xyzw ACC,$vf4,$vf8x\n\t"
        "vmadday.xyzw ACC,$vf5,$vf8y\n\t"
        "vmaddaz.xyzw ACC,$vf6,$vf8z\n\t"
        "vmaddw.xyzw $vf9,$vf7,$vf8w\n\t"
        "sqc2 $vf9,0(%0)"
        :
        : "r"(result), "r"(matrix), "r"(vector)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0ApplyMatrix(Vector *result, const Matrix *matrix, const Vector *vector)
{
    int enabled = DIntr();

    EeVu0ApplyMatrix(result, matrix, vector);
    if (enabled)
        EIntr();
}
