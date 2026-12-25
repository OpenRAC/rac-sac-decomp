/* VehicleSection_Update__FP4Mobyf -- 100 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Overrides the level group of a section: on in mode 1, and off in mode 0 unless the group
 * is already overridden on.
 */

typedef struct SectionParams {
    char pad_00[0x0C];
    unsigned char group;        /* 0x0C */
} SectionParams;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x54 - 0x46];
    struct SectionParams *params;          /* 0x54 */
} Moby;

extern int LEVEL_IsGroupOverridedOn__FUc(unsigned char group);
extern void LEVEL_OverrideGroup__FUcb(unsigned char group, int flag);

void VehicleSection_Update__FP4Mobyf(Moby *section, float dt)
{
    SectionParams *params = section->params;

    if (section->mode == 0) {
        if (!LEVEL_IsGroupOverridedOn__FUc(params->group)) {
            LEVEL_OverrideGroup__FUcb(params->group, 0);
        }
    } else if (section->mode == 1) {
        LEVEL_OverrideGroup__FUcb(params->group, 1);
    }
}
