/* Arena4Camera_Term__FP4Moby -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the lower half of the camera and stops its light rays.
 */

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct CameraParams {
    char pad_00[0x34];
    struct Moby *bottom;            /* 0x34 */
} CameraParams;

typedef struct CameraState {
    char pad_00[0x5C];
    Line_Group rays[2];             /* 0x5C */
} CameraState;

typedef struct Moby {
    char pad_00[0x54];
    CameraParams *params;           /* 0x54 */
    CameraState *state;             /* 0x58 */
} Moby;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);

void Arena4Camera_Term__FP4Moby(Moby *self)
{
    CameraState *state = self->state;
    unsigned int i;

    MOBY_DestroyMoby__FP4MobybN21(self->params->bottom, 1, 1, 1);
    for (i = 0; i < 2; i++)
        Line_Stop__FP10Line_Group(&state->rays[i]);
}
