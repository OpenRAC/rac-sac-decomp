/* SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe -- 120 bytes. LEVEL23.REL 0x0CD390 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8; 6 of 30 words differ.
 * With the default compiler settings the compiled prologue saves the float
 * register before moving the argument and saving the return address, while
 * retail does the general-register work first and saves the float register
 * afterwards. Further on, the scale constant and the 1.0 constant are
 * assigned to each other's float registers, so the multiply and the
 * full-height store use swapped registers. Mismatch class: instruction
 * scheduling in the prologue plus register allocation.
 *
 * Starts the spike lowering: stores a full-height value in one float field
 * and a random descent offset, computed from rand() scaled and biased, in
 * another. Returns zero.
 *
 * Reopen with a source form that does not name the bias multiplier as a
 * separate local (fold the constants into the single expression, or reorder
 * the full-height store ahead of the rand() call) to see whether the
 * constant load order, and so the swapped float registers, follows retail;
 * the prologue order may need a different compiler profile rather than a
 * source change.
 */
typedef struct SpikeActor {
    char pad_00[0x30];
    float f30;                      /* 0x30 */
    float f34;                      /* 0x34 */
} SpikeActor;

typedef struct SpikeActorTroupe {
    char pad_00[0x4];
} SpikeActorTroupe;

extern int rand(void);

int SpikeActor_StartLowering__FP10SpikeActorP16SpikeActorTroupe(SpikeActor *self,
    SpikeActorTroupe *troupe)
{
    float k = -0.033333335f;
    float t;

    t = (float)rand() * 4.656612873077393e-10f;
    self->f34 = 1.0f;
    self->f30 = t * k + 0.06666667f;
    return 0;
}
