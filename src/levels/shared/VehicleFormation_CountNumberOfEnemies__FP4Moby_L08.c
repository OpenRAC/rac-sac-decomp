/* VehicleFormation_CountNumberOfEnemies__FP4Moby -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Adds up the vehicles of a chain of formations, stores the total and sets the count of
 * the vehicles already gone to zero. A total above a thousand ends the walk.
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

extern int D_L08_001F06CC;
extern int D_L08_001F06D0;
extern int VehicleFormation_GetFormationEnemyCount__FP4Moby(Moby *self);

void VehicleFormation_CountNumberOfEnemies__FP4Moby(Moby *self)
{
    unsigned int total = 0;

    while (self != 0) {
        total += VehicleFormation_GetFormationEnemyCount__FP4Moby(self);
        self = self->params->next;
        if (total > 1000)
            break;
    }
    D_L08_001F06CC = total;
    D_L08_001F06D0 = 0;
}
