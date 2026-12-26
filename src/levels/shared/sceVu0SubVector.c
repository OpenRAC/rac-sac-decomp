/* sceVu0SubVector -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Subtracts the second vector from the first.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The difference of two vectors. */
static __inline__ void EeVu0SubVector(Vector *result, const Vector *a, const Vector *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "vsub.xyzw $vf6,$vf4,$vf5\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(a), "r"(b)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0SubVector(Vector *result, const Vector *a, const Vector *b)
{
    int enabled = DIntr();

    EeVu0SubVector(result, a, b);
    if (enabled)
        EIntr();
}
