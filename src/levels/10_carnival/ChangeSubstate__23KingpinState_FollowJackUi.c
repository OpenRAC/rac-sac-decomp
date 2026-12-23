/* ChangeSubstate__23KingpinState_FollowJackUi -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Switches between walking the path and waiting, and blends to the matching
 * animation.
 */

typedef struct KingpinVars {
    char pad_00[0x20];
    int anim;                   /* 0x20 */
} KingpinVars;

typedef struct Moby {
    char pad_00[0x58];
    KingpinVars *state;         /* 0x58 */
} Moby;

typedef struct FollowData {
    unsigned char stopsBeforeWait; /* 0x00 */
    unsigned char stopCount;    /* 0x01 */
    char pad_02[2];
    unsigned int substate;      /* 0x04 */
} FollowData;

typedef struct StateContext {
    char pad_00[0xC];
    FollowData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct KingpinState_FollowJack {
    void *vtable;               /* 0x00 */
    StateContext *context;      /* 0x04 */
} KingpinState_FollowJack;

enum { FOLLOW_WALK, FOLLOW_WAIT };

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned anim, float blend, int a, int b, float start);

void ChangeSubstate__23KingpinState_FollowJackUi(KingpinState_FollowJack *self, unsigned int substate)
{
    Moby *moby = self->context->moby;
    FollowData *data = self->context->data;
    KingpinVars *vars = moby->state;

    data->substate = substate;
    switch (substate) {
    case FOLLOW_WALK:
        vars->anim = 3;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 3, 0.4f, 0, 1, 0.0f);
        break;
    case FOLLOW_WAIT:
        vars->anim = 1;
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 1, 0.4f, 0, 1, 0.0f);
        break;
    }
}
