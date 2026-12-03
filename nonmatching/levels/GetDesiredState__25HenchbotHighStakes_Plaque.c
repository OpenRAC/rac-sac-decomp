/* LEVEL15.REL 0x0EA3A0, gnu-ee-20261015:-O2 -G0.
 * First differing byte at 0x0EA3C7 (84 bytes linked). Recover the original
 * source form for the first differing operation before retrying.
 */

struct State;

struct StateVtable {
    unsigned char prefix[0x10];
    short adjustment;
    int (*can_follow)(void *receiver);
};

struct PlaqueState {
    unsigned char prefix[4];
    void *owner;
    const struct StateVtable *vtable;
};

extern struct State *GetDesiredStateDefault__12StateMachine(void *owner);
extern struct State *GetDesiredState__18HenchbotFollowPath(void *receiver);

struct State *GetDesiredState__25HenchbotHighStakes_Plaque(struct PlaqueState *plaque)
{
    const struct StateVtable *vtable = plaque->vtable;
    int can_follow = vtable->can_follow((unsigned char *)plaque + vtable->adjustment);

    if (can_follow == 0)
        return GetDesiredStateDefault__12StateMachine(plaque->owner);
    return GetDesiredState__18HenchbotFollowPath(plaque);
}
