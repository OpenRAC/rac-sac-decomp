/* GadgetBot_GetNumBotsOnStack__Fv -- 40 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many bots stand on the stack, or 0 unless the stack is in mode 2.
 */

struct Moby;

typedef struct BotStack {
    struct Moby *bots[8]; /* 0x00 */
    unsigned char count; /* 0x20 */
    unsigned char mode; /* 0x21 */
} BotStack;

extern BotStack D_L04_003D26B0;

unsigned int GadgetBot_GetNumBotsOnStack__Fv(void)
{
    BotStack *stack = &D_L04_003D26B0;

    if (stack->mode == 2) {
        return stack->count;
    }
    return 0;
}
