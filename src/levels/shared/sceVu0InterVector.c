/* sceVu0InterVector -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Mixes two vectors: the first with the weight, the second with one minus the weight.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* weight * a + (1 - weight) * b. */
static __inline__ void EeVu0InterVector(Vector *result, const Vector *a, const Vector *b, float weight)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "mfc1 $8,%3\n\t"
        "qmtc2.ni $8,$vf6\n\t"
        "vaddw.x $vf7,$vf0,$vf0w\n\t"
        "vsub.x $vf8,$vf7,$vf6\n\t"
        "vmulax.xyzw ACC,$vf4,$vf6x\n\t"
        "vmaddx.xyzw $vf9,$vf5,$vf8x\n\t"
        "sqc2 $vf9,0(%0)"
        :
        : "r"(result), "r"(a), "r"(b), "f"(weight)
        : "$8", "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0InterVector(Vector *result, const Vector *a, const Vector *b, float weight)
{
    int enabled = DIntr();

    EeVu0InterVector(result, a, b, weight);
    if (enabled)
        EIntr();
}
