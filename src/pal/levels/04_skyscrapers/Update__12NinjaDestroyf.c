/* Update__12NinjaDestroyf -- 268 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the destroyed ninja burst with a sound and bolts halfway through, and removes
 * him 1.12 seconds after the time given by the constant. The handle that the sound call
 * returns is dropped.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x28];
    int flags;                              /* 0x64 */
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

extern const float D_L04_002CE264;
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void MOBY_SpawnBolts__FP4Moby(Moby *moby);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos, float volume, float pitch, int flag, float f2, float f3, float f4);

void Update__12NinjaDestroyf(NinjaDestroy *self, float dt)
{
    Moby *moby = self->machine->moby;
    NinjaDestroyData *data = self->machine->data;

    data->timer += 1.0f / 25.0f;
    if (data->timer >= D_L04_002CE264 + 1.0f + 3.0f * (1.0f / 25.0f)) {
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    } else if (!(moby->flags & 0x20) && data->timer >= D_L04_002CE264 * 0.5f) {
        SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0xB6B470C1, 0x33EBB97E, &moby->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
        self->machine->moby->flags |= 0x20;
        MOBY_SpawnBolts__FP4Moby(moby);
    }
}
