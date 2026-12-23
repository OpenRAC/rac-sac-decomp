/* VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby -- 416 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Repairs a pointer to the enemy part of a vehicle after its data moved: the kind
 * of vehicle decides which fixing routine does it.
 */

typedef struct VehicleEnemy VehicleEnemy;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    void *state;                    /* 0x58 */
} Moby;

extern void Skier_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void Snowmobile_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyJetski_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemySpeedBoat_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyEliteSpeedBoat_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyCar_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyVan_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyCycle_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);
extern void EnemyEliteCar_PointerFixing__FP4MobyPP12VehicleEnemy(Moby *moby, VehicleEnemy **enemy);

void VehicleEnemy_pointerCleanUp__FPP12VehicleEnemyP4Moby(VehicleEnemy **enemy, Moby *moby)
{
    switch (moby->type->id) {
    case 0x82A4A0EDu:
        Skier_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0xCC7FCF15u:
        Snowmobile_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0xD4F39797u:
        EnemyJetski_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0x964444D5u:
        EnemySpeedBoat_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0xB69D5A62u:
        EnemyEliteSpeedBoat_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0x474327CEu:
        EnemyCar_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0x49AF1A1Au:
        EnemyVan_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0x63991936u:
        EnemyCycle_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0xD12DFA65u:
        EnemyEliteCar_PointerFixing__FP4MobyPP12VehicleEnemy(moby, enemy);
        break;
    case 0x564F5433u:
        *enemy = moby->state;
        break;
    }
}
