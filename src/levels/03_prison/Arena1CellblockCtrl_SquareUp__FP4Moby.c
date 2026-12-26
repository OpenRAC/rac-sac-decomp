/* Arena1CellblockCtrl_SquareUp__FP4Moby -- 808 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the three rows of cell blocks of the prison arena back in line with the controller's
 * scroll position: the lower row one row height below it, the middle one at it and the upper one
 * a row height above it, the outer blocks moved by an offset of their own. A block that leaves the
 * scroll range comes back in at the other end.
 */

typedef struct Tie {
    char pad_00[0x34];
    float height; /* 0x34 */
} Tie;

typedef struct CellblockParams {
    char pad_00[0x18];
    Tie *lowerInner[6]; /* 0x18 */
    Tie *lowerOuter[3]; /* 0x30 */
    Tie *middleInner[6]; /* 0x3C */
    Tie *middleOuter[3]; /* 0x54 */
    Tie *upperInner[6]; /* 0x60 */
    Tie *upperOuter[3]; /* 0x78 */
} CellblockParams;

typedef struct CellblockState {
    char pad_00[0x1C];
    float position; /* 0x1C */
    float outerOffset; /* 0x20 */
    float highest; /* 0x24 */
    float lowest; /* 0x28 */
} CellblockState;

typedef struct Moby {
    char pad_00[0x54];
    CellblockParams *params; /* 0x54 */
    CellblockState *state; /* 0x58 */
} Moby;

extern void TIE_SetGeomMatrix__FP3Tie(Tie *tie);

/* Brings a height that left the range back in at its other end. */
static __inline__ void Wrap(const CellblockState *state, float *height)
{
    if (*height < state->lowest) {
        *height = state->highest - (state->lowest - *height);
    } else if (*height > state->highest) {
        *height = state->lowest + (*height - state->highest);
    }
}

void Arena1CellblockCtrl_SquareUp__FP4Moby(Moby *self)
{
    CellblockState *state = self->state;
    CellblockParams *params = self->params;
    unsigned int i;

    Wrap(state, &state->position);
    for (i = 0; i < 6; i++) {
        params->lowerInner[i]->height = state->position - 19.9880009f;
        Wrap(state, &params->lowerInner[i]->height);
        params->middleInner[i]->height = state->position;
        params->upperInner[i]->height = state->position + 19.9880009f;
        Wrap(state, &params->upperInner[i]->height);
        TIE_SetGeomMatrix__FP3Tie(params->lowerInner[i]);
        TIE_SetGeomMatrix__FP3Tie(params->middleInner[i]);
        TIE_SetGeomMatrix__FP3Tie(params->upperInner[i]);
    }
    for (i = 0; i < 3; i++) {
        params->lowerOuter[i]->height = state->position + state->outerOffset - 19.9880009f;
        Wrap(state, &params->lowerOuter[i]->height);
        params->middleOuter[i]->height = state->position + state->outerOffset;
        Wrap(state, &params->middleOuter[i]->height);
        params->upperOuter[i]->height = state->position + state->outerOffset + 19.9880009f;
        Wrap(state, &params->upperOuter[i]->height);
        TIE_SetGeomMatrix__FP3Tie(params->lowerOuter[i]);
        TIE_SetGeomMatrix__FP3Tie(params->middleOuter[i]);
        TIE_SetGeomMatrix__FP3Tie(params->upperOuter[i]);
    }
}
