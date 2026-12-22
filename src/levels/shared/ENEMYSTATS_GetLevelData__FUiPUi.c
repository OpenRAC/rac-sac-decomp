/* ENEMYSTATS_GetLevelData__FUiPUi -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the table with the statistics of the enemies of a level, and its length.
 */

typedef struct EnemyStats {
    char data[0xCC];
} EnemyStats;

extern EnemyStats G_EnemyStats_LEVEL_1_MUSEUM_Data[];
extern EnemyStats G_EnemyStats_LEVEL_1_RATCHET_ARENA_CELLBLOCK_Data[];
extern EnemyStats G_EnemyStats_LEVEL_2_TOKYO_NORMAL_CITY_Data[];
extern EnemyStats G_EnemyStats_LEVEL_2_TOKYO_BOSS_FIGHT_Data[];
extern EnemyStats G_EnemyStats_LEVEL_3_RATCHET_ARENA_CAFETERIA_Data[];
extern EnemyStats G_EnemyStats_LEVEL_4_CARNAVAL_Data[];
extern EnemyStats G_EnemyStats_LEVEL_4_GONDOLA_Data[];
extern EnemyStats G_EnemyStats_LEVEL_5_CASINO_Data[];
extern EnemyStats G_EnemyStats_LEVEL_5_TIMING_HIGH_ROLLER_Data[];
extern EnemyStats G_EnemyStats_LEVEL_5_RATCHET_ARENA_YARD_Data[];
extern EnemyStats G_EnemyStats_LEVEL_6_OPERA_AND_LAB_Data[];
extern EnemyStats G_EnemyStats_LEVEL_6_SPEEDBOAT_Data[];
extern EnemyStats G_EnemyStats_LEVEL_6_QWARK_OPERA_Data[];
extern EnemyStats G_EnemyStats_LEVEL_7_FOUNDRY_Data[];
extern EnemyStats G_EnemyStats_LEVEL_7_GADGEBOT_Data[];
extern EnemyStats G_EnemyStats_LEVEL_7_RATCHET_ARENA_SHOWER_Data[];
extern EnemyStats G_EnemyStats_LEVEL_8_SARGASSO_Data[];
extern EnemyStats G_EnemyStats_LEVEL_08_QWARK_SPACE_Data[];
extern EnemyStats G_EnemyStats_LEVEL_09_QWARK_DAM_Data[];
extern EnemyStats G_EnemyStats_LEVEL_9_RATCHET_ARENA_ESCAPE_Data[];
extern EnemyStats G_EnemyStats_LEVEL_9_CAR_CHASE_Data[];
extern EnemyStats G_EnemyStats_LEVEL_10_GADGEBOT_Data[];
extern EnemyStats G_EnemyStats_LEVEL_10_UNDERWATER_BASE_Data[];
extern EnemyStats G_EnemyStats_LEVEL_10_BOSS_Data[];

EnemyStats *ENEMYSTATS_GetLevelData__FUiPUi(unsigned int level, unsigned int *count)
{
    EnemyStats *table;
    unsigned int length;

    switch (level) {
    case 1:
        length = 5;
        table = G_EnemyStats_LEVEL_1_MUSEUM_Data;
        break;
    case 3:
        length = 15;
        table = G_EnemyStats_LEVEL_1_RATCHET_ARENA_CELLBLOCK_Data;
        break;
    case 4:
        length = 5;
        table = G_EnemyStats_LEVEL_2_TOKYO_NORMAL_CITY_Data;
        break;
    case 5:
        length = 3;
        table = G_EnemyStats_LEVEL_2_TOKYO_BOSS_FIGHT_Data;
        break;
    case 9:
        length = 15;
        table = G_EnemyStats_LEVEL_3_RATCHET_ARENA_CAFETERIA_Data;
        break;
    case 10:
        length = 4;
        table = G_EnemyStats_LEVEL_4_CARNAVAL_Data;
        break;
    case 11:
        length = 5;
        table = G_EnemyStats_LEVEL_4_GONDOLA_Data;
        break;
    case 13:
        length = 1;
        table = G_EnemyStats_LEVEL_5_CASINO_Data;
        break;
    case 15:
        length = 2;
        table = G_EnemyStats_LEVEL_5_TIMING_HIGH_ROLLER_Data;
        break;
    case 14:
        length = 17;
        table = G_EnemyStats_LEVEL_5_RATCHET_ARENA_YARD_Data;
        break;
    case 16:
        length = 5;
        table = G_EnemyStats_LEVEL_6_OPERA_AND_LAB_Data;
        break;
    case 17:
        length = 1;
        table = G_EnemyStats_LEVEL_6_SPEEDBOAT_Data;
        break;
    case 18:
        length = 11;
        table = G_EnemyStats_LEVEL_6_QWARK_OPERA_Data;
        break;
    case 19:
        length = 4;
        table = G_EnemyStats_LEVEL_7_FOUNDRY_Data;
        break;
    case 20:
        length = 2;
        table = G_EnemyStats_LEVEL_7_GADGEBOT_Data;
        break;
    case 21:
        length = 8;
        table = G_EnemyStats_LEVEL_7_RATCHET_ARENA_SHOWER_Data;
        break;
    case 22:
        length = 10;
        table = G_EnemyStats_LEVEL_8_SARGASSO_Data;
        break;
    case 23:
        length = 8;
        table = G_EnemyStats_LEVEL_08_QWARK_SPACE_Data;
        break;
    case 27:
        length = 12;
        table = G_EnemyStats_LEVEL_09_QWARK_DAM_Data;
        break;
    case 25:
        length = 17;
        table = G_EnemyStats_LEVEL_9_RATCHET_ARENA_ESCAPE_Data;
        break;
    case 26:
        length = 1;
        table = G_EnemyStats_LEVEL_9_CAR_CHASE_Data;
        break;
    case 28:
        length = 3;
        table = G_EnemyStats_LEVEL_10_GADGEBOT_Data;
        break;
    case 29:
        length = 5;
        table = G_EnemyStats_LEVEL_10_UNDERWATER_BASE_Data;
        break;
    case 30:
        length = 4;
        table = G_EnemyStats_LEVEL_10_BOSS_Data;
        break;
    default:
        length = 0;
        table = 0;
        break;
    }
    *count = length;
    return table;
}
