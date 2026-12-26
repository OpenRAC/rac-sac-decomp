/* func_00179720 -- 124 bytes.
 *
 * Copies a matrix and adds a vector to its position, with interrupts off.
 * It is the boot copy of sceVu0TransMatrix.
 *
 * SYSTEM BLOCK: the copies are in $a3 to $t1 while $v1 and $a0 are free;
 * docs/system-blocks.md has the evidence.
 */

typedef struct Vector {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Matrix {
    Vector row[4];
} Matrix;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* Three rows are copied; the vector is added to the fourth. */
static __inline__ void EeTransMatrix(Matrix *result, const Matrix *matrix, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%2)\n\t"
        "lqc2 $vf5,0x30(%1)\n\t"
        "lq $7,0(%1)\n\t"
        "lq $8,0x10(%1)\n\t"
        "lq $9,0x20(%1)\n\t"
        "vadd.xyz $vf5,$vf5,$vf4\n\t"
        "sq $7,0(%0)\n\t"
        "sq $8,0x10(%0)\n\t"
        "sq $9,0x20(%0)\n\t"
        "sqc2 $vf5,0x30(%0)"
        :
        : "r"(result), "r"(matrix), "r"(vector)
        : "$7", "$8", "$9", "memory");
}

void func_00179720(Matrix *result, const Matrix *matrix, const Vector *vector)
{
    int enabled = func_0019A4F0();

    EeTransMatrix(result, matrix, vector);
    if (enabled)
        func_0019A540();
}
