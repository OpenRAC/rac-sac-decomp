/* Update__12PirateWanderf -- 284 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Walks to the chosen point, waits there for a random time, then starts again
 * with another point.
 */

typedef struct Moby Moby;

typedef struct WanderData {
    int moving;                             /* 0x00 */
    int waiting;                            /* 0x04 */
    float wait;                             /* 0x08 */
} WanderData;

typedef struct FloatRange {
    float min;                              /* 0x00 */
    float max;                              /* 0x04 */
} FloatRange;

/* One virtual method: the adjustment of `this`, then the function. */
typedef struct VMethod {
    short delta;
    short index;
    void (*func)();
} VMethod;

typedef struct StateMachine {
    char pad_00[0x0C];
    WanderData *data;                       /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct State {
    void *unk_00;                           /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const VMethod *vtbl;                    /* 0x08 */
    const void *config;                     /* 0x0C */
} State;

extern const FloatRange D_L23_00244BA8;
extern int rand(void);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);
extern void Update__20BasicNavigateToPointf(State *self, float dt);

/* A random number from 0 to 1. */
static __inline__ float Random(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomInRange(float min, float max)
{
    float range = max - min;

    return min + range * Random();
}

void Update__12PirateWanderf(State *self, float dt)
{
    WanderData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    if (data->waiting == 1) {
        data->wait -= 1.0f / 25.0f;
        if (data->wait <= 0.0f)
            self->vtbl[4].func((char *)self + self->vtbl[4].delta);
    } else if (data->waiting == 0) {
        Update__20BasicNavigateToPointf(self, dt);
        if (data->moving == 0) {
            data->waiting = 1;
            data->wait = RandomInRange(D_L23_00244BA8.min, D_L23_00244BA8.max);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
        }
    }
}
