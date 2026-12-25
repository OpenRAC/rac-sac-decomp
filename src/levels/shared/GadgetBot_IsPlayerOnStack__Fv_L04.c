/* GadgetBot_IsPlayerOnStack__Fv -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player bot is the topmost bot of the stack.
 */

struct Moby;

extern unsigned int GadgetBot_GetNumBotsOnStack__Fv(void);
typedef struct PlayerBot {
    struct Moby *moby;                     /* 0x00 */
} PlayerBot;

extern PlayerBot D_L04_00289A14;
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

int GadgetBot_IsPlayerOnStack__Fv(void)
{
    unsigned int n = GadgetBot_GetNumBotsOnStack__Fv();

    if (n == 0)
        return 0;
    return D_L04_003D26B0.bots[n - 1] == D_L04_00289A14.moby;
}
