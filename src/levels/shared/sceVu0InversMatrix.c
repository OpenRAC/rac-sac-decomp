/* sceVu0InversMatrix -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The inverse of a placement (a rotation and a position), with interrupts off:
 * the rotation is transposed and the position is turned back through it.
 *
 * SYSTEM BLOCK: the work is in $t0 to $t7 while $v1 and $a0 are free;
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

/* Transposes the rotation; the new position is minus the old one through it. */
static __inline__ void EeInversMatrix(Matrix *result, const Matrix *matrix)
{
    __asm__ __volatile__(
        "lq $8,0(%1)\n\t"
        "lq $9,0x10(%1)\n\t"
        "lq $10,0x20(%1)\n\t"
        "lqc2 $vf4,0x30(%1)\n\t"
        "vmove.xyzw $vf5,$vf4\n\t"
        "vsub.xyz $vf4,$vf4,$vf4\n\t"
        "vmove.xyzw $vf9,$vf4\n\t"
        "qmfc2.ni $11,$vf4\n\t"
        "pextlw $12,$9,$8\n\t"
        "pextuw $13,$9,$8\n\t"
        "pextlw $14,$11,$10\n\t"
        "pextuw $15,$11,$10\n\t"
        "pcpyld $8,$14,$12\n\t"
        "pcpyud $9,$12,$14\n\t"
        "pcpyld $10,$15,$13\n\t"
        "qmtc2.ni $8,$vf6\n\t"
        "qmtc2.ni $9,$vf7\n\t"
        "qmtc2.ni $10,$vf8\n\t"
        "vmulax.xyz ACC,$vf6,$vf5x\n\t"
        "vmadday.xyz ACC,$vf7,$vf5y\n\t"
        "vmaddz.xyz $vf4,$vf8,$vf5z\n\t"
        "vsub.xyz $vf4,$vf9,$vf4\n\t"
        "sq $8,0(%0)\n\t"
        "sq $9,0x10(%0)\n\t"
        "sq $10,0x20(%0)\n\t"
        "sqc2 $vf4,0x30(%0)"
        :
        : "r"(result), "r"(matrix)
        : "$8", "$9", "$10", "$11", "$12", "$13", "$14", "$15", "memory");
}

void sceVu0InversMatrix(Matrix *result, const Matrix *matrix)
{
    int enabled = DIntr();

    EeInversMatrix(result, matrix);
    if (enabled)
        EIntr();
}
