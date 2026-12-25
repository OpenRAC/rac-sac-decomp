/* SwitchToTurn__7FireGunf -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Enters the turning phase, picking one of two animations by the cosine of
 * the angle to the target.
 */

typedef struct FireGunData {
    char pad_00[0x4];
    int phase; /* 0x04 */
    float timer; /* 0x08 */
} FireGunData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    FireGunData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} StateMachine;

typedef struct FireGun {
    char pad_00[0x4];
    StateMachine *machine; /* 0x04 */
} FireGun;

extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int b, float start);

void SwitchToTurn__7FireGunf(FireGun *self, float cosine)
{
    Moby *moby = self->machine->moby;
    FireGunData *data = self->machine->data;

    if (cosine <= 0.6f) {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 0, 0.125f, 0, 1, 0.0f);
    } else {
        MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
    }
    data->phase = 0;
}
