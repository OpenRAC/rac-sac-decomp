/* OperaSeaGod_Term__FP4Moby -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the eight parts of the sea god and its spotlight, and stops its
 * sound.
 */

#define NUM_PARTS 8

typedef struct Spotlight Spotlight;

typedef struct SeaGodParams {
    char pad_00[0x10];
    struct Moby *parts[NUM_PARTS];  /* 0x10 */
} SeaGodParams;

typedef struct SeaGodState {
    char pad_00[0x20];
    Spotlight *spotlight;           /* 0x20 */
    unsigned int sound;             /* 0x24 */
} SeaGodState;

typedef struct Moby {
    char pad_00[0x54];
    SeaGodParams *params;           /* 0x54 */
    SeaGodState *state;             /* 0x58 */
} Moby;

extern unsigned int G_invalidSoundHandle;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Spotlight_Destroy__FP9Spotlight(Spotlight *spotlight);
extern int SOUND_IsHandleValid__FUi(unsigned int handle);
extern void SOUND_StopPositionalSound__FUib(unsigned int handle, int stop);

void OperaSeaGod_Term__FP4Moby(Moby *self)
{
    SeaGodParams *params = self->params;
    SeaGodState *state = self->state;
    unsigned int i;

    for (i = 0; i < NUM_PARTS; i++)
        MOBY_DestroyMoby__FP4MobybN21(params->parts[i], 1, 1, 1);
    if (state->spotlight != 0)
        Spotlight_Destroy__FP9Spotlight(state->spotlight);
    if (SOUND_IsHandleValid__FUi(state->sound)) {
        SOUND_StopPositionalSound__FUib(state->sound, 1);
        state->sound = G_invalidSoundHandle;
    }
}
