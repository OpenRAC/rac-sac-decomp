/* Vaporize__23ArenaReaperSpikeContentP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys a reaper spike with a firecracker effect, reports a miss to the owner
 * when there is one and stops the sound of the spike.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SpikeState {
    char pad_00[0xA0];
    unsigned int sound;             /* 0xA0 */
} SpikeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    SpikeState *state;              /* 0x58 */
} Moby;

typedef struct ArenaReaperSpikeContent {
    Moby *owner;                    /* 0x00 */
} ArenaReaperSpikeContent;

extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);
extern void ArenaReaperBeast_ModAccuracy__FP4Mobyb(Moby *moby, int hit);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);

void Vaporize__23ArenaReaperSpikeContentP4Moby(ArenaReaperSpikeContent *self, Moby *moby)
{
    SpikeState *state = moby->state;

    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x28, &moby->pos);
    if (self->owner != 0)
        ArenaReaperBeast_ModAccuracy__FP4Mobyb(self->owner, 0);
    MOBY_StopSound__FUi(state->sound);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
