/* sceVu0Normalize -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Divides the first three components of a vector by its length. The last component of
 * the result is zero.
 * Interrupts are off while the vector registers are in use.
 */

typedef struct Vector { float x, y, z, w; } __attribute__((aligned(16))) Vector;

/* A vector divided by its length: a square root, then a division. Two empty instructions, as in the retail code. */
static __inline__ void EeVu0Normalize(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lqc2 $vf4,0(%1)\n\t"
        "vmul.xyz $vf5,$vf4,$vf4\n\t"
        "vaddy.x $vf5,$vf5,$vf5y\n\t"
        "vaddz.x $vf5,$vf5,$vf5z\n\t"
        "vsqrt Q,$vf5x\n\t"
        "vwaitq\n\t"
        "vaddq.x $vf5,$vf0,Q\n\t"
        "vnop\n\t"
        "vnop\n\t"
        "vdiv Q,$vf0w,$vf5x\n\t"
        "vsub.xyzw $vf6,$vf0,$vf0\n\t"
        "vwaitq\n\t"
        "vmulq.xyz $vf6,$vf4,Q\n\t"
        "sqc2 $vf6,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "memory");
}

extern int DIntr(void);
extern int EIntr(void);

void sceVu0Normalize(Vector *result, const Vector *vector)
{
    int enabled = DIntr();

    EeVu0Normalize(result, vector);
    if (enabled)
        EIntr();
}
