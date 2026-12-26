/* sceVu0OuterProduct -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The cross product of two vectors; the last component of the result is zero.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* The cross product of two vectors, with a zero as last component. */
static __inline__ void EeVu0OuterProduct(Vector *result, const Vector *a, const Vector *b)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "lqc2 $vf5,0(%2)\n\t"
        "vopmula.xyz ACC,$vf4,$vf5\n\t"
        "vopmsub.xyz $vf6,$vf5,$vf4\n\t"
        "vsub.w $vf6,$vf6,$vf6\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(a), "r"(b)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0OuterProduct(Vector *result, const Vector *a, const Vector *b)
{
    int enabled = DIntr();

    EeVu0OuterProduct(result, a, b);
    if (enabled)
        EIntr();
}
