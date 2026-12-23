/* Begin__11LemurRanged -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the ranged attack state: clears the first byte of the state's
 * transient data and blends the lemur into its attack animation.
 */

typedef struct Moby Moby;

typedef struct LemurRangedData {
    unsigned char unk_00;           /* 0x00 */
} LemurRangedData;

typedef struct StateMachine {
    char pad_00[0xC];
    LemurRangedData *data;          /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct State {
    int field_00;                   /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} State;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);

void Begin__11LemurRanged(State *self)
{
    LemurRangedData *data = self->machine->data;
    Moby *moby = self->machine->moby;

    data->unk_00 = 0;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 18, 0.125f, 0, 1, 0.0f);
}
