/* GetDesiredState__13BasicPlayAnim -- 152 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Asks for the next state when the set duration is over or, without a duration,
 * when the animation has ended; until then for the running one.
 */

typedef struct Moby Moby;
typedef struct State State;

typedef struct PlayAnimData {
    float elapsed;          /* 0x00 */
} PlayAnimData;

typedef struct StateMachine {
    char pad_00[0x04];
    State *active;          /* 0x04 */
    char pad_08[0x04];
    PlayAnimData *data;     /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateMachine;

typedef struct BasicPlayAnimConfig {
    unsigned int anim;      /* 0x00 */
    float duration;         /* 0x04 */
    float speed;            /* 0x08 */
    float start;            /* 0x0C */
    unsigned char loop;     /* 0x10 */
    unsigned char snap;     /* 0x11 */
} BasicPlayAnimConfig;

typedef struct BasicPlayAnim {
    char pad_00[0x04];
    StateMachine *machine;              /* 0x04 */
    char pad_08[0x04];
    const BasicPlayAnimConfig *config;  /* 0x0C */
    State *nextState;                   /* 0x10 */
} BasicPlayAnim;

extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);

typedef struct Bool {
    unsigned char value;    /* 0x00 */
} Bool;

static __inline__ Bool IsZero(float value)
{
    Bool zero;

    zero.value = 1;
    if (!(__builtin_fabsf(value) <= 0.00001f)) {
        zero.value = 0;
    }
    return zero;
}

State *GetDesiredState__13BasicPlayAnim(BasicPlayAnim *self)
{
    Moby *moby = self->machine->moby;
    PlayAnimData *data = self->machine->data;
    float duration = self->config->duration;

    if (IsZero(duration).value) {
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, self->config->loop != 0)) {
            return self->nextState;
        }
    } else if (data->elapsed >= duration) {
        return self->nextState;
    }
    return self->machine->active;
}
