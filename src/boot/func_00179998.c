/* func_00179998 -- 88 bytes.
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

extern int func_0019A4F0(void);
extern int func_0019A540(void);

void func_00179998(Matrix *matrix)
{
    int enabled = func_0019A4F0();

    EeVu0UnitMatrix(matrix);
    if (enabled)
        func_0019A540();
}
