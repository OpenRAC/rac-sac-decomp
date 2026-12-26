/* sceVu0DivVectorXYZ -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Divides the first three components of a vector by a number and copies the last one.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The first three components divided by a number. */
static __inline__ void EeVu0DivVectorXYZ(Vector *result, const Vector *vector, float divisor)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2.ni $8,$vf5\n\t"
        "vdiv Q,$vf0w,$vf5x\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf4,$vf4,Q\n\t"
        "sqc2 $vf4,0(%0)"
        :
        : "r"(result), "r"(vector), "f"(divisor)
        : "$8", "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0DivVectorXYZ(Vector *result, const Vector *vector, float divisor)
{
    int enabled = DIntr();

    EeVu0DivVectorXYZ(result, vector, divisor);
    if (enabled)
        EIntr();
}
