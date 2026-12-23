/* Doppleganger_SetSuspicionPoint__FP4MobyPC4VEC3 -- 52 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes the enemy suspicious of the given point.
 */

typedef struct VEC3 VEC3;

typedef struct Alert_Data {
    int unk_00;
} Alert_Data;

typedef struct EnemyState {
    char pad_00[0x44];
    Alert_Data alert;               /* 0x44 */
} EnemyState;

typedef struct Moby Moby;

typedef struct EnemyParams {
    char pad_00[0x38];
    Moby *alertMoby;                /* 0x38 */
} EnemyParams;

struct Moby {
    char pad_00[0x54];
    EnemyParams *params;            /* 0x54 */
    EnemyState *state;              /* 0x58 */
};

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
    Moby *alertMoby, Moby *self, Alert_Data *alert, int level, const VEC3 *point);

void Doppleganger_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *self, const VEC3 *point)
{
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
        self->params->alertMoby, self, &self->state->alert, 2, point);
}
