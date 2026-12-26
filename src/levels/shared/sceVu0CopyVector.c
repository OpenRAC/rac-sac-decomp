/* sceVu0CopyVector -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Copies a vector of four floats, sixteen bytes at a time, with interrupts off.
 *
 * SYSTEM BLOCK: the copy works in $a2 while $v1, $a0 and $a1 are free, like the
 * first of the four copies in sceVu0CopyMatrix beside it; docs/system-blocks.md
 * has the evidence.
 */

typedef struct Vector {
    float x, y, z, w;
} __attribute__((aligned(16))) Vector;

extern int DIntr(void);
extern int EIntr(void);

/* One quadword in, one quadword out. */
static __inline__ void EeCopyVector(Vector *result, const Vector *vector)
{
    __asm__ __volatile__(
        "lq $6,0(%1)\n\t"
        "sq $6,0(%0)"
        :
        : "r"(result), "r"(vector)
        : "$6", "memory");
}

void sceVu0CopyVector(Vector *result, const Vector *vector)
{
    int enabled = DIntr();

    EeCopyVector(result, vector);
    if (enabled)
        EIntr();
}
