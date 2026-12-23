/* Level08EndDoorLockLogic_Init__FP4Moby -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Arms the skill point progress byte while its flag is still unset, then puts
 * the lock in its first phase.
 */

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
} Moby;

typedef struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char field_0D; /* 0x0D */
} SkillPointTempData;

extern SkillPointTempData g_skillPointTempData;
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int flag, unsigned char bit);

int Level08EndDoorLockLogic_Init__FP4Moby(Moby *self)
{
    if (!GLOBAL_GetFlagBit__FUiUc(0x1D, 6)) {
        g_skillPointTempData.field_0D = 1;
    }
    self->phase = 0;
    self->mode = 1;
    return 1;
}
