/* OmniKeyForceField_UpdateWallSize__FP4Moby -- 220 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shrinks the wall of a closing force field, taking it out of the world grid
 * once it is gone, or grows the wall of an opening one to its full size.
 */

/* An object's entry in the world grid, kept by index. */
typedef struct WorldGridBoundedLink {
    unsigned short index;       /* 0x00 */
    unsigned char kind;         /* 0x02 */
    unsigned char grid;         /* 0x03 */
    struct Moby *owner;         /* 0x04 */
} WorldGridBoundedLink;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

typedef struct ForceFieldState {
    WorldGridBoundedLink link;  /* 0x00 */
    char pad_08[0x40];
    float width;                /* 0x48 */
    float fullWidth;            /* 0x4C */
} ForceFieldState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    ForceFieldState *state;     /* 0x58 */
} Moby;

extern WorldGrid G_dynaGrid[];
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);

static __inline__ void RemoveBounded(WorldGrid *grid, WorldGridBoundedLink *link)
{
    if (link->index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, link->index);
        link->index = 0xFFFF;
    }
}

void OmniKeyForceField_UpdateWallSize__FP4Moby(Moby *self)
{
    ForceFieldState *state = self->state;

    if (self->mode == 1) {
        state->width -= 0.2f;
        if (state->width <= 0.0f) {
            state->width = 0.0f;
            self->mode = 2;
            RemoveBounded(&G_dynaGrid[state->link.grid], &state->link);
        }
    } else if (self->mode == 3) {
        state->width += 0.2f;
        if (state->width >= state->fullWidth) {
            state->width = state->fullWidth;
            self->mode = 0;
        }
    }
}
