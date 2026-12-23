/* Level08Fan_StartTangled__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shifts the fan sideways to its tangled position, switches it to the tangled
 * mode and marks its parameters.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct FanParams {
    char pad_00[0x14];
    unsigned char tangled;      /* 0x14 */
} FanParams;

typedef struct FanState {
    char pad_00[0x1C];
    float distance;             /* 0x1C */
    char pad_20[4];
    float dir_x;                /* 0x24 */
    float dir_z;                /* 0x28 */
} FanState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0xE];
    FanParams *params;          /* 0x54 */
    FanState *state;            /* 0x58 */
    char pad_5C[0x18];
    unsigned short drawFlags;   /* 0x74 */
} Moby;

extern void MOBY_Moved__FP4Moby(Moby *moby);

void Level08Fan_StartTangled__FP4Moby(Moby *self)
{
    FanParams *params = self->params;
    FanState *state = self->state;
    VEC3 *pos = &self->pos;
    float distance = state->distance;

    pos->x += state->dir_x * distance;
    pos->z += state->dir_z * distance;
    self->mode = 4;
    self->drawFlags = 0;
    params->tangled = 1;
    MOBY_Moved__FP4Moby(self);
}
