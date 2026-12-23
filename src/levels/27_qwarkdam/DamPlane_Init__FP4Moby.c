/* DamPlane_Init__FP4Moby -- 68 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a plane: no sound playing yet, and its object flags.
 */

typedef struct SoundHandle {
    int id;
} SoundHandle;

typedef struct PlaneState {
    int unk_00;                     /* 0x00 */
    SoundHandle sound;              /* 0x04 */
} PlaneState;

typedef struct Moby {
    char pad_00[0x58];
    PlaneState *state;              /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[0x10];
    unsigned int unk_78_0 : 16;     /* 0x78 */
    unsigned int unk_78_16 : 4;
    unsigned int unk_78_20 : 12;
} Moby;

extern SoundHandle G_invalidSoundHandle;

int DamPlane_Init__FP4Moby(Moby *self)
{
    PlaneState *state = self->state;

    state->unk_00 = 0;
    state->sound = G_invalidSoundHandle;
    self->flags |= 0x20;
    self->unk_78_16 = 3;
    return 1;
}
