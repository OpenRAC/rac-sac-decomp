/* NoStrafeZone_FixLinks__FP4Moby -- 112 bytes. LEVEL19.REL 0x100D98 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x4; 7 of 28 words differ.
 * Both versions keep the link base in one saved register and the loop
 * pointer in the other, with identical loop bodies. The compiled code loads
 * the base into the loop register and then copies it to the base register,
 * while retail does those two steps in the opposite order, and the prologue
 * saves are ordered differently. This is a scheduling mismatch, not a
 * saved-register allocation difference.
 *
 * Re-initializes two groups of four trigger links reached through the
 * moby's link pointer: the first group starting at the pointer and the
 * second at an offset of 0x10 from it.
 *
 * Reopen with the second group reached by continuing the same incrementing
 * pointer or by indexing the link array, so the base value is no longer a
 * live separate variable, and see whether the allocation order flips.
 */
struct TriggerLink {
    int word;
};

struct Moby {
    unsigned char prefix[0x54];
    struct TriggerLink *links;   /* 0x54 */
};

extern unsigned int MOBY_InitTriggerLink__FP11TriggerLink(struct TriggerLink *link);

void NoStrafeZone_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *base;
    struct TriggerLink *p;
    unsigned int i;

    base = (unsigned char *)object->links;
    p = (struct TriggerLink *)base;
    for (i = 0; i < 4; i++) {
        MOBY_InitTriggerLink__FP11TriggerLink(p);
        p++;
    }
    p = (struct TriggerLink *)(base + 0x10);
    for (i = 0; i < 4; i++) {
        MOBY_InitTriggerLink__FP11TriggerLink(p);
        p++;
    }
}
