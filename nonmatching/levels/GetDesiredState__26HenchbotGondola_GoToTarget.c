/* GetDesiredState__26HenchbotGondola_GoToTarget -- 48 bytes. LEVEL11.REL 0x0E0F80 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0xA; 5 of 12 words differ.
 * The attempt keeps the middle object pointer in a different temporary than
 * retail, which also moves the owner load and the compare operand into
 * different temporaries; the control flow and instruction count are the
 * same. Mismatch class is register allocation.
 *
 * Checks whether the controller linked from this state's middle object has
 * this state as its owner, and if so forwards the middle object's target to
 * the gondola desired-state routine.
 *
 * Reopen with the middle pointer never held in a named local (chained
 * member access repeated in the condition and the call). The named-local
 * and early-return forms were already tried and gave the same allocation,
 * so do not reopen with those.
 */
typedef struct GoToLink {
    char pad_00[0x4];
    void *owner;                /* 0x04 */
} GoToLink;

typedef struct GoToMid {
    char pad_00[0xC];
    GoToLink *link;             /* 0x0C */
    void *target;               /* 0x10 */
} GoToMid;

typedef struct GoToState {
    char pad_00[0x4];
    GoToMid *mid;               /* 0x04 */
} GoToState;

extern void HenchbotGondola_GetDesiredState__FP4Moby(void *moby);

void GetDesiredState__26HenchbotGondola_GoToTarget(GoToState *self)
{
    GoToMid *mid = self->mid;

    if (mid->link->owner == self)
        HenchbotGondola_GetDesiredState__FP4Moby(mid->target);
}
