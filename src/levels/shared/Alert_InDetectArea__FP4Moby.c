/* Alert_InDetectArea__FP4Moby -- 128 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the hero is inside the alert area, or, once the alert is
 * active, inside its second area.
 */

typedef struct Alert_Params {
    struct Trigger *area;        /* 0x00 */
    char pad_04[8];
    struct Trigger *activeArea;  /* 0x0C */
} Alert_Params;

typedef struct Alert_State {
    char pad_00[0x10];
    unsigned char active;        /* 0x10 */
} Alert_State;

typedef struct Moby {
    char pad_00[0x54];
    Alert_Params *params;        /* 0x54 */
    Alert_State *state;          /* 0x58 */
} Moby;

extern int ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(unsigned int index,
                                                         const struct Trigger *trigger);

int Alert_InDetectArea__FP4Moby(Moby *self)
{
    Alert_Params *params = self->params;
    Alert_State *state = self->state;
    int inside = 0;

    if (ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(0, params->area) ||
        (state->active && params->activeArea &&
         ENEMYTARGET_CheckInsideTrigger__FUiPC7Trigger(0, params->activeArea)))
        inside = 1;
    return inside;
}
