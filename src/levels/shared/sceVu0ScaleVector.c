/* sceVu0ScaleVector -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the four components of a vector by a number.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector times a number. */
static __inline__ void EeVu0ScaleVector(Vector *result, const Vector *vector, float scale)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2.ni $8,$vf5\n\t"
        "vmulx.xyzw $vf6,$vf4,$vf5x\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(vector), "f"(scale)
        : "$8", "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0ScaleVector(Vector *result, const Vector *vector, float scale)
{
    int enabled = DIntr();

    EeVu0ScaleVector(result, vector, scale);
    if (enabled)
        EIntr();
}
