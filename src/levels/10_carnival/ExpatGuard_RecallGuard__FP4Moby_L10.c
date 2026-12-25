/* ExpatGuard_RecallGuard__FP4Moby -- 56 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Calls the guard back to the Kingpin and ends its alert.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GuardParams {
    char pad_00[0x34];
    struct Moby *controller;        /* 0x34 */
} GuardParams;

typedef struct Alert_Data {
    char pad_00[0x10];
    unsigned int level;             /* 0x10 */
} Alert_Data;

typedef struct GuardData {
    char pad_00[0x88];
    Alert_Data alert;               /* 0x88 */
} GuardData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuardParams *params;            /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(struct Moby *controller, struct Moby *moby,
                                                                                     Alert_Data *alert, int level, const VEC3 *pos);

void ExpatGuard_RecallGuard__FP4Moby(Moby *moby)
{
    GuardParams *params = moby->params;
    GuardData *data = moby->data;

    moby->mode = 0;
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->controller, moby, &data->alert, 0, 0);
}
