/* Lvl07CameraBottom_DamageAlertChange__FP4MobyPC4VEC3 -- 88 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Raises the alarm when the camera is hit: alerts its controller to the point and
 * switches the camera to the highest threat level.
 */

typedef struct Moby {
    char pad_00[0x54];
    struct Params *params;                  /* 0x54 */
    struct State *state;                    /* 0x58 */
} Moby;

typedef struct Params {
    Moby *controller;                       /* 0x00 */
} Params;

typedef struct State {
    char pad_00[0x28];
    int alert[1];                           /* 0x28 */
} State;

extern void Alert_SetAlerted__FP4MobyPC4VEC3(Moby *moby, const void *point);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
    Moby *controller, Moby *moby, void *alert, int level, const void *point);

void Lvl07CameraBottom_DamageAlertChange__FP4MobyPC4VEC3(Moby *self, const void *point)
{
    Params *params = self->params;
    State *state = self->state;

    Alert_SetAlerted__FP4MobyPC4VEC3(params->controller, point);
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
        params->controller, self, state->alert, 3, 0);
}
