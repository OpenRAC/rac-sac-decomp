/* EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi -- 60 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates the particle group for an energy charge and records the charge
 * config pointer in the group record.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_188370.c.
 */

typedef struct EnergyChargeGroup {
    char pad00[0x24];
    const void *config;        /* 0x24 */
} EnergyChargeGroup;

extern void PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(void *group, int count, int mode);

void EnergyCharge_CreateGroup__FP17EnergyChargeGroupPC18EnergyChargeConfigi(EnergyChargeGroup *group, const void *config, int count)
{
    PAR_CreateGroup__FP9PAR_Groupi13PAR_BlockMode(group, count, 0);
    group->config = config;
}
