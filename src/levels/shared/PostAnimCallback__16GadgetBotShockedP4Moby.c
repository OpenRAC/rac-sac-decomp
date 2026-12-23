/* PostAnimCallback__16GadgetBotShockedP4Moby -- 92 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns the electric shock effect on the animated moby, once per activation.
 */

typedef struct Moby Moby;
struct PLAYER;

typedef struct MobyShockedConfig MobyShockedConfig;

typedef struct ShockedData {
    unsigned char spawned;                  /* 0x00 */
} ShockedData;

typedef struct StateMachine {
    char pad_00[0xC];
    ShockedData *data;                      /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct GadgetBotShocked {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} GadgetBotShocked;

extern const MobyShockedConfig D_L04_002CCDE0;
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, Moby *source, int sound);

void PostAnimCallback__16GadgetBotShockedP4Moby(GadgetBotShocked *self, Moby *moby)
{
    ShockedData *data = self->machine->data;

    if (!data->spawned) {
        MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(moby, &D_L04_002CCDE0, 0.0f, 0, 0, 1, 0, 1);
        data->spawned = 1;
    }
}
