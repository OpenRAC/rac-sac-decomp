/* Begin__23ExpatGondola_Reposition -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the reposition timers and calculates the navigation point.
 */

typedef struct GondolaMobyState {
    char pad_00[0xA0];
    unsigned int field_A0;      /* 0xA0 */
    unsigned int field_A4;      /* 0xA4 */
} GondolaMobyState;

typedef struct Moby {
    char pad_00[0x58];
    GondolaMobyState *state;    /* 0x58 */
} Moby;

typedef struct StateContext {
    char pad_00[0xC];
    unsigned int *data;         /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateContext;

typedef struct ExpatGondola_Reposition {
    void *vtable;
    StateContext *context;      /* 0x04 */
} ExpatGondola_Reposition;

extern void CalcNavPoint__23ExpatGondola_RepositionP4Moby(ExpatGondola_Reposition *self, Moby *moby);

void Begin__23ExpatGondola_Reposition(ExpatGondola_Reposition *self)
{
    Moby *moby = self->context->moby;
    unsigned int *data = self->context->data;
    GondolaMobyState *state = moby->state;

    *data = 0;
    state->field_A0 = 0;
    state->field_A4 = 0;
    CalcNavPoint__23ExpatGondola_RepositionP4Moby(self, moby);
}
