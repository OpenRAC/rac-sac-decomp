/* Punched__15JOAT_Reposition -- 108 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Plays the animation of a taken punch, at most once in a while and never on top of itself.
 */

typedef struct JoatMove {
    int move;                                   /* 0x00 */
    int range;                                  /* 0x04 */
    float wait;                                 /* 0x08 */
    unsigned char ready;                        /* 0x0C */
    int punchDelay;                             /* 0x10 */
} JoatMove;

typedef struct JoatState {
    char pad_000[0x120];
    int anim;                                   /* 0x120 */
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

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int restart, int loop, float start);

static __inline__ void PlayAnim(Moby *moby, int anim, float blend)
{
    moby->state->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, anim, blend, 0, 1, 0.0f);
}

void Punched__15JOAT_Reposition(JOAT_Reposition *self)
{
    Moby *moby = self->context->moby;
    JoatMove *move = self->context->move;
    JoatState *state = moby->state;

    if (move->punchDelay <= 0 && state->anim != 7) {
        move->punchDelay = 250;
        PlayAnim(moby, 7, 0.15f);
    }
}
