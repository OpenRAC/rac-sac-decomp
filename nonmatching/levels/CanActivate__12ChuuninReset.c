/* CanActivate__12ChuuninReset -- 68 bytes. LEVEL4.REL 0x0C0560 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x22; 7 of 17 words differ. The compiled body
 * is 64 bytes.
 * Everything up to the trigger selection matches. After that, retail loads
 * the active-player pointer into the other temporary register and negates
 * the result with an exclusive-or against one followed by a byte-width
 * mask, while the attempt loads the pointer into a different register and
 * converts the result with a set-if-less-than compare. Mismatch class:
 * register allocation plus boolean-return form.
 *
 * Activation check that follows the owner's link chain to a trigger source,
 * picks the primary trigger (or the fallback when the primary is unset),
 * and returns true when the active player is not inside that trigger.
 *
 * Reopen with the enclosing function declared as returning an unsigned char
 * (or a bool-like type), keeping the logical negation of the callee's int
 * result, since the byte mask follows the negation and so narrows this
 * function's own return value rather than the callee's.
 */
struct ChuuninTriggerOwner {
    unsigned char pad_00[0x54];
    struct ChuuninTriggerSource *source;    /* 0x54 */
};

struct ChuuninTriggerSource {
    unsigned char pad_00[0x10];
    void *fallback;                         /* 0x10 */
    unsigned char pad_14[0x28];
    void *primary;                          /* 0x3C */
};

struct ChuuninLink {
    unsigned char pad_00[0x4];
    struct ChuuninLinkB *link;              /* 0x04 */
};

struct ChuuninLinkB {
    unsigned char pad_00[0x10];
    struct ChuuninTriggerOwner *owner;      /* 0x10 */
};

struct PLAYER {
    unsigned char pad_00[0x2A4];
    unsigned int index;                     /* 0x2A4 */
};

extern struct PLAYER *g_pActivePlayer;
extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int index, const void *trigger);

int CanActivate__12ChuuninReset(struct ChuuninLink *self)
{
    struct ChuuninTriggerSource *src = self->link->owner->source;
    void *trigger = src->primary;

    if (trigger == 0)
        trigger = src->fallback;
    return !ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(g_pActivePlayer->index, trigger);
}
