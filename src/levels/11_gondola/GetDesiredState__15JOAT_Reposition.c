/* GetDesiredState__15JOAT_Reposition -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Stays in this state until the move is ready, then asks for the attack chosen before.
 */

typedef struct JoatMove {
    int move;                                   /* 0x00 */
    int range;                                  /* 0x04 */
    float unk_08;                               /* 0x08 */
    unsigned char ready;                        /* 0x0C */
    int punchDelay;                             /* 0x10 */
} JoatMove;

typedef struct JoatState {
    char pad_00[0x20];
    void *nextAttack;                           /* 0x20 */
} JoatState;

typedef struct Moby {
    char pad_00[0x58];
    JoatState *state;                           /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0xC];
    JoatMove *move;                             /* 0x0C */
    Moby *moby;                                 /* 0x10 */
} StateContext;

typedef struct JOAT_Reposition {
    void *next;                                 /* 0x00 */
    StateContext *context;                      /* 0x04 */
    const void *vtable;                         /* 0x08 */
    unsigned char enabled;                      /* 0x0C */
} JOAT_Reposition;

void *GetDesiredState__15JOAT_Reposition(JOAT_Reposition *self)
{
    JoatMove *move = self->context->move;
    Moby *moby = self->context->moby;
    JoatState *state = moby->state;

    if (!move->ready)
        return self;
    return state->nextAttack;
}
