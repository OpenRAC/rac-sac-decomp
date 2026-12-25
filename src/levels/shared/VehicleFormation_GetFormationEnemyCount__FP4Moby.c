/* VehicleFormation_GetFormationEnemyCount__FP4Moby -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns how many vehicles the kind of a formation has.
 */

typedef struct FormationParams {
    struct Moby *next;              /* 0x00 */
    float duration;                 /* 0x04 */
    char pad_08[5];
    unsigned char formation;        /* 0x0D */
} FormationParams;

typedef struct Moby {
    char pad_00[0x54];
    FormationParams *params;        /* 0x54 */
} Moby;

typedef struct FormationConfig {
    int enemyCount;                 /* 0x00 */
    char pad_04[0xC];
} FormationConfig;

extern FormationConfig D_L08_00225040[];

int VehicleFormation_GetFormationEnemyCount__FP4Moby(Moby *self)
{
    return D_L08_00225040[self->params->formation].enemyCount;
}
