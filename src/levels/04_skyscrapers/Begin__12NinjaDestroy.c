/* Begin__12NinjaDestroy -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the end of the ninja: takes him out of the list he is linked in, plays the
 * animation and starts the timer.
 */

typedef struct Link {
    struct Link *next;                      /* 0x00 */
    char pad_04[0x10];
    struct Link *previous;                  /* 0x14 */
} Link;

typedef struct NinjaState {
    char pad_00[0x8];
    Link link;                              /* 0x08 */
    char pad_20[0x224];
    const void *hitConfig;                  /* 0x244 */
    char pad_248[0x89];
    unsigned char status;                   /* 0x2D1 */
} NinjaState;

typedef struct Moby {
    char pad_00[0x58];
    NinjaState *state;                      /* 0x58 */
} Moby;

typedef struct NinjaDestroyData {
    float timer;                            /* 0x00 */
} NinjaDestroyData;

typedef struct StateMachine {
    void *first;                            /* 0x00 */
    void *current;                          /* 0x04 */
    void *previous;                         /* 0x08 */
    NinjaDestroyData *data;                             /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;


typedef struct NinjaDestroy {
    void *vtable;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} NinjaDestroy;

extern const char D_L04_002CE260[];
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int loop, int force, float start);

static __inline__ void Unlink(Link *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0) {
            link->next->previous = link->previous;
        }
        link->previous = 0;
    }
}

void Begin__12NinjaDestroy(NinjaDestroy *self)
{
    NinjaDestroyData *data = self->machine->data;
    NinjaState *state = self->machine->moby->state;

    Unlink(&state->link);
    state->status = 3;
    state->hitConfig = D_L04_002CE260;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->machine->moby, 4, 0.125f, 0, 1, 0.0f);
    data->timer = 0.0f;
}
