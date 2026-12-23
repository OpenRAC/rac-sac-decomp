/* Wrench_RemoveGlow__FP4Moby -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Walks the six part slots of the wrench's state: each occupied slot is
 * either the currently updating part (which is cleared) or is destroyed,
 * and the slot is emptied.
 */

typedef struct WrenchState {
    char pad_00[0xE0];
    void *parts[6];                 /* 0xE0 */
} WrenchState;

typedef struct Moby {
    char pad_00[0x58];
    WrenchState *state;             /* 0x58 */
} Moby;

extern void *g_part_updatingPar;
extern void PAR_UnitDestroy__FPv(void *part);

#define RELEASE(slot) do { \
    void *part = (slot); \
    if (part != 0) { \
        if (part == g_part_updatingPar) g_part_updatingPar = 0; \
        else PAR_UnitDestroy__FPv(part); \
        (slot) = 0; \
    } \
} while (0)

void Wrench_RemoveGlow__FP4Moby(Moby *self)
{
    WrenchState *state = self->state;
    unsigned int i;

    for (i = 0; i < 6; i++)
        RELEASE(state->parts[i]);
}
