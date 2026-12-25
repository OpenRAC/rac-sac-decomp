/* GadgetBot_PlayerIsStacked__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player bot is one of the bots of the stack, while
 * the stack's mode is not 0.
 */

struct Moby;

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct BotStack {
    struct Moby *bots[3];           /* 0x00 */
    VEC3 pos;                       /* 0x0C */
    float unk_18;                   /* 0x18 */
    char pad_1C[4];
    unsigned char count;            /* 0x20 */
    unsigned char mode;             /* 0x21 */
    unsigned char unk_22;           /* 0x22 */
} BotStack;

extern BotStack D_L04_003D26B0;

typedef struct PlayerBot {
    struct Moby *moby;                     /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;

int GadgetBot_PlayerIsStacked__Fv(void)
{
    BotStack *stack = &D_L04_003D26B0;
    unsigned int i;

    if (!stack->mode)
        return 0;
    for (i = 0; i < 3; i++) {
        if (stack->bots[i] == D_L04_00289A14.moby)
            return 1;
    }
    return 0;
}
