/* StaticMidge_SetupAsClone__FP4Moby -- 72 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Prepares a copy of the midge: puts it on the walkable ground, in its third state and
 * marked as a clone.
 */

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct Navigate Navigate;

typedef struct MidgeState {
    char pad_000[0x30];
    int state;                      /* 0x030 */
    char pad_034[0x1E0];
    unsigned char isClone;          /* 0x214 */
} MidgeState;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 position;                  /* 0x30 */
    char pad_40[0x14];
    Navigate *navigate;             /* 0x54 */
    MidgeState *state;              /* 0x58 */
} Moby;

extern int Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(const Navigate *navigate, VEC4 *position,
                                                         unsigned char *moved, unsigned int flags);

void StaticMidge_SetupAsClone__FP4Moby(Moby *self)
{
    MidgeState *state = self->state;

    Navigate_MakeValidPos__FPC8NavigateP4VEC4PbUi(self->navigate, &self->position, 0, 4);
    state->state = 3;
    state->isClone = 1;
}
