/* ArenaHunterDrone_Term__FP4Moby -- 144 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the hunter drone: stops its light rays when they are running and takes the
 * drone out of the dynamic world grid.
 */

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0x10];
    struct WorldGridTransientLink **previous;   /* 0x14 */
} WorldGridTransientLink;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct HunterDroneState {
    char pad_00[0x20];
    Line_Group rays[7];             /* 0x020 */
    char pad_2C0[0xA8];
    WorldGridTransientLink link;    /* 0x368 */
} HunterDroneState;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    HunterDroneState *state;        /* 0x58 */
} Moby;

extern void Line_Stop__FP10Line_Group(Line_Group *group);

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        *link->previous = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

void ArenaHunterDrone_Term__FP4Moby(Moby *self)
{
    HunterDroneState *state = self->state;

    if (self->mode == 1) {
        unsigned int i;

        for (i = 0; i < 7; i++) {
            Line_Stop__FP10Line_Group(&state->rays[i]);
        }
    }
    UnlinkTransient(&state->link);
}
