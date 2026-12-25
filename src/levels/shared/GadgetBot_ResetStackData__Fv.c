/* GadgetBot_ResetStackData__Fv -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Empties the stack of gadget bots and clears its mode and the x and z of its
 * position; the y keeps its old value.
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

extern VEC3 g_zeroVec3;

void GadgetBot_ResetStackData__Fv(void)
{
    BotStack *stack = &D_L04_003D26B0;
    unsigned int i;

    for (i = 0; i < 3; i++)
        stack->bots[i] = 0;
    stack->pos.x = g_zeroVec3.x;
    stack->pos.z = g_zeroVec3.z;
    stack->mode = 0;
    stack->count = 0;
    stack->unk_22 = 0;
    stack->unk_18 = 0.0f;
}
