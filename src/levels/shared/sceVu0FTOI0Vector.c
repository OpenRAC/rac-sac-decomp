/* sceVu0FTOI0Vector -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Converts a vector to integers.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector converted to integers. */
static __inline__ void EeVu0FTOI0Vector(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "vftoi0.xyzw $vf5,$vf4\n\t"
        "sqc2 $vf5,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0FTOI0Vector(Vector *result, const Vector *vector)
{
    int enabled = DIntr();

    EeVu0FTOI0Vector(result, vector);
    if (enabled)
        EIntr();
}
