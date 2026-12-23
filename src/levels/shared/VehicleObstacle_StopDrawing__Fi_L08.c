/* VehicleObstacle_StopDrawing__Fi -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Hides every obstacle of a group. A wave of destruction target that was still
 * standing spoils the skill point.
 */

typedef struct {
    char pad_00[0x45];
    unsigned char mode; /* 0x45 */
    char pad_46[0x1E];
    int flags;          /* 0x64 */
} Moby;

typedef struct {
    Moby **mobys; /* 0x00 */
    int count;    /* 0x04 */
} ObstacleGroup;

typedef struct {
    char pad_00[0xA];
    unsigned char field_0A; /* 0x0A */
    char pad_0B[3];
    unsigned char field_0E; /* 0x0E */
} SkillPointTempData;

extern ObstacleGroup D_L08_00322508[];
extern SkillPointTempData g_skillPointTempData;

extern int VehicleObstacle_IsWaveOfDestructionTarget__FP4Moby(Moby *moby);

void VehicleObstacle_StopDrawing__Fi(int group)
{
    ObstacleGroup *obstacles = &D_L08_00322508[group];
    int i;

    for (i = 0; i < obstacles->count; i++) {
        Moby *moby = obstacles->mobys[i];

        if (g_skillPointTempData.field_0E > 0 && g_skillPointTempData.field_0E < 0x40 && moby->mode != 1
            && VehicleObstacle_IsWaveOfDestructionTarget__FP4Moby(moby) && g_skillPointTempData.field_0A == 0) {
            g_skillPointTempData.field_0E = 0x80;
        }
        if (moby->mode == 2) {
            moby->flags &= ~0x20;
        }
        moby->mode = 0;
        moby->flags &= ~8;
        moby->flags &= ~0x2000000;
    }
}
