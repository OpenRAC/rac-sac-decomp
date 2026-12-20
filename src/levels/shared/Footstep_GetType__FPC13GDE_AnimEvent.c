/* Footstep_GetType__FPC13GDE_AnimEvent -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the index of the event's type in the nine-entry footstep type
 * table, or nine when the type is not listed.
 */

struct GDE_AnimEvent {
    unsigned char pad_00[0x34];  /* 0x00 */
    int type;                    /* 0x34 */
};

extern int D_L01_002AECA8[9];

int Footstep_GetType__FPC13GDE_AnimEvent(const struct GDE_AnimEvent *event)
{
    int i;

    for (i = 0; i < 9; i++) {
        if (event->type == D_L01_002AECA8[i])
            return i;
    }
    return 9;
}
