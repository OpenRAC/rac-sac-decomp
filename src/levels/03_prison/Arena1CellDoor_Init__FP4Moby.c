/* Arena1CellDoor_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Records the height of the door above the tie it is linked to and clears its sound.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Tie {
    char pad_00[0x34];
    float height;                   /* 0x34 */
} Tie;

typedef struct DoorParams {
    Tie *tie;                       /* 0x00 */
} DoorParams;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

typedef struct DoorState {
    float height;                   /* 0x00 */
    SoundHandle sound;              /* 0x04 */
} DoorState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    DoorParams *params;             /* 0x54 */
    DoorState *state;               /* 0x58 */
} Moby;

extern SoundHandle G_invalidSoundHandle;

int Arena1CellDoor_Init__FP4Moby(Moby *self)
{
    DoorParams *params = self->params;
    DoorState *state = self->state;

    state->height = self->matrix.row[3].y - params->tie->height;
    state->sound = G_invalidSoundHandle;
    return 1;
}
