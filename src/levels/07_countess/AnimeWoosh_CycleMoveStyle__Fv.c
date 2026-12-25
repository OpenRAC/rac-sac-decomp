/* AnimeWoosh_CycleMoveStyle__Fv -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the next of the three move styles of the woosh effect.
 */

typedef struct AnimeWooshState {
    const struct AnimeWooshConfig *config; /* 0x00 */
    int mode;                       /* 0x04 */
    int moveStyle;                  /* 0x08 */
} AnimeWooshState;

extern AnimeWooshState D_L07_0039F230;

static __inline__ void CycleMoveStyle(AnimeWooshState *state, int last)
{
    state->moveStyle++;
    if (state->moveStyle > last) {
        state->moveStyle = 0;
    }
}

void AnimeWoosh_CycleMoveStyle__Fv(void)
{
    CycleMoveStyle(&D_L07_0039F230, 2);
}
