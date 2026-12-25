/* Update__18Doppleganger_Deathf -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the doppleganger once half of its death animation has played.
 */

struct Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    struct Moby *moby; /* 0x10 */
} StateMachine;

typedef struct State {
    int unk_00;
    StateMachine *machine; /* 0x04 */
} State;

extern float MOBY_GetMobyAnimTime__FPC4Moby(const struct Moby *moby);
extern int MOBY_GetMobyAnim__FPC4Moby(const struct Moby *moby);
extern float MOBY_GetMobyAnimDuration__FPC4MobyUi(const struct Moby *moby, unsigned int anim);
extern void Doppleganger_Destroy__FP4Moby(struct Moby *moby);

void Update__18Doppleganger_Deathf(State *self, float dt)
{
    struct Moby *moby = self->machine->moby;
    float time = MOBY_GetMobyAnimTime__FPC4Moby(moby);
    float duration = MOBY_GetMobyAnimDuration__FPC4MobyUi(moby, MOBY_GetMobyAnim__FPC4Moby(moby));

    if (time * 2.0f >= duration) {
        Doppleganger_Destroy__FP4Moby(moby);
    }
}
