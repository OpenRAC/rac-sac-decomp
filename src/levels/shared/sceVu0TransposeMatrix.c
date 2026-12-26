/* sceVu0TransposeMatrix -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swaps the rows and the columns of a matrix, with interrupts off.
 *
 * SYSTEM BLOCK: the work is in $t0 to $t7 while $v1 and $a0 to $a3 are free;
 * docs/system-blocks.md has the evidence.
 */

typedef struct Vector {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

typedef struct Matrix {
    Vector row[4];
} Matrix;

extern int DIntr(void);
extern int EIntr(void);

/* The rows of the result are the columns of the matrix. */
static __inline__ void EeTransposeMatrix(Matrix *result, const Matrix *matrix)
{
    __asm__ __volatile__(
        "lq $8,0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lq $11,0x30(%1)\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "pcpyud $11,$13,$15\n\t"
        "sq $8,0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sq $11,0x30(%0)"
        :
        : "r"(result), "r"(matrix)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void sceVu0TransposeMatrix(Matrix *result, const Matrix *matrix)
{
    int enabled = DIntr();

    EeTransposeMatrix(result, matrix);
    if (enabled)
        EIntr();
}
