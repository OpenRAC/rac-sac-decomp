/* GadgetBot_IsInStack__FP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the given moby is one of the gadget bots currently on the
 * stack: searches the stack table for it, up to the bot count.
 */

struct Moby;

extern unsigned int GadgetBot_GetNumBotsOnStack__Fv(void);
extern struct Moby *D_L04_003D26B0[];

int GadgetBot_IsInStack__FP4Moby(struct Moby *self)
{
    unsigned int n;
    unsigned int i;

    n = GadgetBot_GetNumBotsOnStack__Fv();
    if (n == 0)
        return 0;
    for (i = 0; i < n; i++) {
        if (D_L04_003D26B0[i] == self)
            return 1;
    }
    return 0;
}
