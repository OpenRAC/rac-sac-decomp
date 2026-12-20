/* GetDesiredState__21HenchbotCarnival_Bite -- 56 bytes. LEVEL10.REL 0x0E0AD8 (1 placement).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x1C; 2 of 14 words differ.
 * Identical in shape to the gondola variant: the attempt emits the store
 * before the second call with the argument copy in the delay slot, whereas
 * retail copies the argument first and fills the delay slot with the store.
 * Mismatch class is instruction scheduling of a store against an argument
 * move; pointer and integer return types made no difference.
 *
 * Refreshes the carnival henchbot's desired state by asking the carnival
 * routine for the owner's moby, stores the result in the bite object, then
 * calls the basic melee desired-state routine on the same object.
 *
 * Reopen with a form that changes how the second call's argument is
 * produced (a cast or differently typed alias of the object), or after
 * finding a bite function in the same module whose store and call order has
 * been shown to match retail.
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

extern void *HenchbotCarnival_GetDesiredState__FP4Moby(struct Moby *moby);
extern void GetDesiredState__10BasicMelee(struct HenchbotBite *self);

void GetDesiredState__21HenchbotCarnival_Bite(struct HenchbotBite *self)
{
    self->desired = HenchbotCarnival_GetDesiredState__FP4Moby(self->owner->moby);
    GetDesiredState__10BasicMelee(self);
}
