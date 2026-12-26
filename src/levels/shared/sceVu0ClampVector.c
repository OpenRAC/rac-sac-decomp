/* sceVu0ClampVector -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Limits the four components of a vector to a range.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector limited to a range. */
static __inline__ void EeVu0ClampVector(Vector *result, const Vector *vector, float minimum, float maximum)
{
    __asm__ __volatile__(
        "mfc1 $8,%2\n\t"
        "mfc1 $9,%3\n\t"
        "lqc2 $vf6,0(%1)\n\t"
        "qmtc2.ni $8,$vf4\n\t"
        "qmtc2.ni $9,$vf5\n\t"
        "vmaxx.xyzw $vf6,$vf6,$vf4x\n\t"
        "vminix.xyzw $vf6,$vf6,$vf5x\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(vector), "f"(minimum), "f"(maximum)
        : "$8", "$9", "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0ClampVector(Vector *result, const Vector *vector, float minimum, float maximum)
{
    int enabled = DIntr();

    EeVu0ClampVector(result, vector, minimum, maximum);
    if (enabled)
        EIntr();
}
