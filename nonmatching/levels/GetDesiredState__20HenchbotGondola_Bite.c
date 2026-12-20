/* GetDesiredState__20HenchbotGondola_Bite -- 56 bytes. LEVEL11.REL 0x0E0EE0 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 2 of 14 words differ.
 * Everything matches until the second call: the attempt stores the first
 * call's result before the call and puts the argument copy in the delay
 * slot, while retail copies the argument first and puts the store in the
 * delay slot. Mismatch class is instruction scheduling of a store against
 * an argument move.
 *
 * Refreshes the gondola henchbot's desired state by asking the gondola
 * routine for the owner's moby, stores the result in the bite object, then
 * calls the basic melee desired-state routine on the same object.
 *
 * Reopen with a source form where the second call's argument is a
 * separately derived pointer (for example a cast or base-class view of the
 * object), or after finding a bite function in the same module whose store
 * and call order has been shown to match retail.
 */
struct Moby;

struct HenchbotBiteOwner {
    unsigned char pad00[0x10];
    struct Moby *moby;          /* 0x10 */
};

struct HenchbotBite {
    unsigned char pad00[0x4];
    struct HenchbotBiteOwner *owner;    /* 0x04 */
    unsigned char pad08[0x8];
    void *desired;              /* 0x10 */
};

extern void *HenchbotGondola_GetDesiredState__FP4Moby(struct Moby *moby);
extern void GetDesiredState__10BasicMelee(struct HenchbotBite *self);

void GetDesiredState__20HenchbotGondola_Bite(struct HenchbotBite *self)
{
    self->desired = HenchbotGondola_GetDesiredState__FP4Moby(self->owner->moby);
    GetDesiredState__10BasicMelee(self);
}
