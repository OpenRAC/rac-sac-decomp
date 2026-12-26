/* sceVu0UnitMatrix -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Writes the identity matrix.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;
typedef struct Matrix { Vector row[4]; } Matrix;

/* The identity matrix: the last row, then each row turned by one component. */
static __inline__ void EeVu0UnitMatrix(Matrix *matrix)
{
    __asm__ __volatile__(
        "vsub.xyzw $vf4,$vf0,$vf0\n\t"
        "vadd.w $vf4,$vf4,$vf0\n\t"
        "vmr32.xyzw $vf5,$vf4\n\t"
        "vmr32.xyzw $vf6,$vf5\n\t"
        "vmr32.xyzw $vf7,$vf6\n\t"
        "sqc2 $vf4,0x30(%0)\n\t"
        "sqc2 $vf5,0x20(%0)\n\t"
        "sqc2 $vf6,0x10(%0)\n\t"
        "sqc2 $vf7,0(%0)"
        :
        : "r"(matrix)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0UnitMatrix(Matrix *matrix)
{
    int enabled = DIntr();

    EeVu0UnitMatrix(matrix);
    if (enabled)
        EIntr();
}
