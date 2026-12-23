/* Lvl07Camera_Term__FP4Moby -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a security camera: takes it out of the world grid, destroys its lower half
 * and stops its laser lines and its sound.
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned char u8;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;                 /* 0x14 */
} GridLink;

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
    struct State *state;                    /* 0x58 */
} Moby;

typedef struct Params {
    char pad_00[0x38];
    Moby *bottom;                           /* 0x38 */
} Params;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct State {
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    char pad_20[0x54];
    u32 sound;                              /* 0x74 */
    Line_Group lines[2];                    /* 0x78 */
    char pad_138[0x40];
    u8 linesActive;                         /* 0x178 */
} State;

extern u32 G_invalidSoundHandle;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Line_Stop__FP10Line_Group(Line_Group *lines);
extern void MOBY_StopSound__FUi(u32 handle);

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

void Lvl07Camera_Term__FP4Moby(Moby *self)
{
    State *state = self->state;
    Params *params = self->params;
    u32 i;

    UnlinkNode(&state->link);
    MOBY_DestroyMoby__FP4MobybN21(params->bottom, 1, 1, 1);
    if (state->linesActive) {
        for (i = 0; i < 2; i++) {
            Line_Stop__FP10Line_Group(&state->lines[i]);
        }
    }
    if (state->sound != G_invalidSoundHandle) {
        MOBY_StopSound__FUi(state->sound);
    }
}
