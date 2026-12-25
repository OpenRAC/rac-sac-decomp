/* Klunk_AnimEventCB__FP4MobyP13GDE_AnimEvent -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Notes in Klunk's state that his animation 124 has reached its marked event.
 */

typedef struct KlunkState {
    char pad_00[0xA5];
    unsigned char field_A5;         /* 0xA5 */
} KlunkState;

typedef struct Moby {
    char pad_00[0x58];
    KlunkState *state;              /* 0x58 */
} Moby;

typedef struct GDE_AnimEvent {
    char pad_00[0x24];
    unsigned int id;                /* 0x24 */
} GDE_AnimEvent;

extern Moby *D_L30_0025D8B4;

extern int MOBY_GetMobyAnim__FPC4Moby(const Moby *moby);

int Klunk_AnimEventCB__FP4MobyP13GDE_AnimEvent(Moby *moby, GDE_AnimEvent *event)
{
    KlunkState *state = D_L30_0025D8B4->state;

    if (event->id == 0x0FDA0134) {
        if (MOBY_GetMobyAnim__FPC4Moby(moby) == 124)
            state->field_A5 = 1;
    }
    return 0;
}
