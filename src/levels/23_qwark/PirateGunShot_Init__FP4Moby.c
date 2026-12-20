/* PirateGunShot_Init__FP4Moby -- 48 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Initializes the pirate gun shot state: installs the content vtable when the
 * state block exists, clears the first and third words and sets the scale to 1.0.
 * Adapted from OpenRAC/rac-sac-decomp src/levels/shared/BladeSlingerShot_Init__FP4Moby.c.
 */

extern char _vt$20PirateGunShotContent[];

struct Moby;

typedef struct PirateGunShotState {
    int field_00;           /* 0x00 */
    void *vtable;           /* 0x04 */
    int field_08;           /* 0x08 */
    float scale;            /* 0x0C */
} PirateGunShotState;

typedef struct Moby {
    char pad_00[0x58];
    PirateGunShotState *state;  /* 0x58 */
} Moby;

int PirateGunShot_Init__FP4Moby(Moby *self)
{
    PirateGunShotState *state = self->state;

    if (state != 0) {
        state->vtable = _vt$20PirateGunShotContent;
    }
    state->field_00 = 0;
    state->field_08 = 0;
    state->scale = 1.0f;
    return 1;
}
