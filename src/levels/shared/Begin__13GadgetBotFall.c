/* Begin__13GadgetBotFall -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the falling animation of the bot and resets the time of the fall.
 */

struct State;
struct Moby;

typedef struct StateMachine {
    int field_00;
    struct State *active;           /* 0x04 */
    char pad_08[4];
    void *data;                     /* 0x0C */
    struct Moby *moby;              /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;
    StateMachine *machine;          /* 0x04 */
} State;

typedef struct Moby Moby;

typedef struct FallData {
    float time;                     /* 0x00 */
} FallData;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend,
                                              int loop, int restart, float start);

void Begin__13GadgetBotFall(State *self)
{
    Moby *moby = self->machine->moby;
    FallData *data = self->machine->data;

    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
    data->time = 0.0f;
}
