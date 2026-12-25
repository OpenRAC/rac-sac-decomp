/* VehicleSection_CheckSingleFileTriggers__FP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the active formation in single file when one of its enemies is inside a
 * trigger of the section.
 */

typedef struct Trigger Trigger;

typedef struct TriggerList {
    Trigger *triggers[0]; /* 0x00, as many as the group counts */
} TriggerList;

typedef struct TriggerGroup {
    char pad_00[0x45];
    unsigned char count; /* 0x45 */
    char pad_46[0xE];
    TriggerList *list;   /* 0x54 */
} TriggerGroup;

typedef struct VehicleSectionParams {
    char pad_00[0x10];
    TriggerGroup *singleFile; /* 0x10 */
} VehicleSectionParams;

typedef struct Moby {
    char pad_00[0x54];
    VehicleSectionParams *params; /* 0x54 */
} Moby;

extern Moby *VehicleFormation_GetActiveFormation__Fv(void);
extern int VehicleFormation_AnyEnemiesInsideTrigger__FP4MobyPC7Trigger(Moby *formation, const Trigger *trigger);
extern void VehicleFormation_SetSingleFile__FP4Moby(Moby *formation);

void VehicleSection_CheckSingleFileTriggers__FP4Moby(Moby *moby)
{
    VehicleSectionParams *params = moby->params;

    if (params->singleFile != 0) {
        Moby *formation = VehicleFormation_GetActiveFormation__Fv();

        if (formation != 0) {
            TriggerGroup *group = params->singleFile;
            int count = group->count;
            int i;

            for (i = 0; i < count; i++) {
                if (VehicleFormation_AnyEnemiesInsideTrigger__FP4MobyPC7Trigger(formation, group->list->triggers[i])) {
                    VehicleFormation_SetSingleFile__FP4Moby(formation);
                    return;
                }
            }
        }
    }
}
