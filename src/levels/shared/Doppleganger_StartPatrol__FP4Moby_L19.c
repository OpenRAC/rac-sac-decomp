/* Doppleganger_StartPatrol__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears a flag byte in the parameters of the doppleganger and
 * returns its alert to the lowest level.
 */

typedef struct Alert_Data {
    int unk_00;
} Alert_Data;

typedef struct DopplegangerParams {
    char pad_00[0x38];
    struct Moby *alertMoby; /* 0x38 */
    char pad_3C[0x3];
    unsigned char field_3F; /* 0x3F */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x44];
    Alert_Data alert; /* 0x44 */
} DopplegangerState;

typedef struct Moby {
    char pad_00[0x54];
    DopplegangerParams *params; /* 0x54 */
    DopplegangerState *state; /* 0x58 */
} Moby;

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(void *moby, void *owner, void *data, int level, const void *pos);

void Doppleganger_StartPatrol__FP4Moby(Moby *self)
{
    DopplegangerParams *params = self->params;
    DopplegangerState *state = self->state;

    params->field_3F = 0;
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
        params->alertMoby, self, &state->alert, 0, 0);
}
