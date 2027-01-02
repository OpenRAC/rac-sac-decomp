/* KlunkGadgetbotAttack_Attack__FP4Moby -- 200 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the four gadgetbots fire one after the other, at an interval that depends on the
 * difficulty, then goes back to the waiting phase.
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

extern int LEVEL_GetDifficulty__Fv(void);
extern void KlunkGadgetbot_Fire__FP4Moby(Moby *self);

void KlunkGadgetbotAttack_Attack__FP4Moby(Moby *self)
{
    AttackState *state = self->state;
    int interval = LEVEL_GetDifficulty__Fv() * 25.0f + 17.0f;

    if (state->timer % interval == 0) {
        Moby *bot = state->bots[state->current];

        if (!(bot->flags & 6))
            KlunkGadgetbot_Fire__FP4Moby(bot);
        state->current++;
        if (state->current >= 4)
            self->mode = 2;
    }
    state->timer++;
}
