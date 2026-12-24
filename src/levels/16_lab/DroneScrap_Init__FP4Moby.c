/* DroneScrap_Init__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets a piece of drone scrap up: short draw and update distances, and no owner
 * or vector set yet.
 */

typedef struct ScrapState {
    struct Moby *owner;             /* 0x00 */
    struct VEC3 *unk_04;            /* 0x04 */
} ScrapState;

typedef struct Moby {
    char pad_00[0x58];
    ScrapState *state;              /* 0x58 */
    char pad_5C[0x1A];
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

int DroneScrap_Init__FP4Moby(Moby *self)
{
    ScrapState *state = self->state;

    self->drawDistance = 40;
    self->updateDistance = 40;
    state->owner = 0;
    state->unk_04 = 0;
    return 1;
}
