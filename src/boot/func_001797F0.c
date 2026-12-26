/* func_001797F0 -- 100 bytes.
 *
 * Copies a matrix, sixteen bytes at a time, with interrupts off.
 * It is the boot copy of sceVu0CopyMatrix.
 *
 * SYSTEM BLOCK: the copy works in $a2 to $t1 while $v1, $a0 and $a1 are free;
 * docs/system-blocks.md has the evidence.
 */

typedef struct Matrix {
    float row[4][4];
} __attribute__((aligned(16))) Matrix;

extern int func_0019A4F0(void);
extern int func_0019A540(void);

/* All four rows in, then all four rows out. */
static __inline__ void EeCopyMatrix(Matrix *result, const Matrix *matrix)
{
    __asm__ __volatile__(
        "lq $6,0(%1)\n\t"
        "lq $7,0x10(%1)\n\t"
        "lq $8,0x20(%1)\n\t"
        "lq $9,0x30(%1)\n\t"
        "sq $6,0(%0)\n\t"
        "sq $7,0x10(%0)\n\t"
        "sq $8,0x20(%0)\n\t"
        "sq $9,0x30(%0)"
        :
        : "r"(result), "r"(matrix)
        : "$6", "$7", "$8", "$9", "memory");
}

void func_001797F0(Matrix *result, const Matrix *matrix)
{
    int enabled = func_0019A4F0();

    EeCopyMatrix(result, matrix);
    if (enabled)
        func_0019A540();
}
