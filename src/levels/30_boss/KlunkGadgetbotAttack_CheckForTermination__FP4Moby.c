/* KlunkGadgetbotAttack_CheckForTermination__FP4Moby -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the attack object once none of its four gadgetbots is active any more.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MATRIX4 {
    VEC3 left;                      /* 0x00 */
    float leftW;
    VEC3 up;                        /* 0x10 */
    float upW;
    VEC3 at;                        /* 0x20 */
    float atW;
    VEC3 pos;                       /* 0x30 */
    float posW;
} MATRIX4;

typedef struct AttackState {
    VEC3 velocity;                  /* 0x00 */
    struct Moby *bots[4];           /* 0x0C */
    int timer;                      /* 0x1C */
    int current;                    /* 0x20 */
} AttackState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    AttackState *state;         /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void KlunkGadgetbotAttack_CheckForTermination__FP4Moby(Moby *self)
{
    AttackState *state = self->state;
    int numGone = 0;
    int i;

    for (i = 0; i < 4; i++) {
        if ((state->bots[i]->flags & 0xF) != 1)
            numGone++;
    }
    if (numGone == 4)
        MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
