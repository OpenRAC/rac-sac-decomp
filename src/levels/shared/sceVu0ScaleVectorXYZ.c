/* sceVu0ScaleVectorXYZ -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Multiplies the first three components of a vector by a number and copies the last
 * one.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The first three components times a number. */
static __inline__ void EeVu0ScaleVectorXYZ(Vector *result, const Vector *vector, float scale)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "mfc1 $8,%2\n\t"
        "qmtc2.ni $8,$vf5\n\t"
        "vmulx.xyz $vf4,$vf4,$vf5x\n\t"
        "sqc2 $vf4,0(%0)"
        :
        : "r"(result), "r"(vector), "f"(scale)
        : "$8", "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0ScaleVectorXYZ(Vector *result, const Vector *vector, float scale)
{
    int enabled = DIntr();

    EeVu0ScaleVectorXYZ(result, vector, scale);
    if (enabled)
        EIntr();
}
