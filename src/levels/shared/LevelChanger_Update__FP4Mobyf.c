/* LevelChanger_Update__FP4Mobyf -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends the level when the player steps into the trigger, unlocks the next one
 * if asked to, and removes the object.
 */

typedef struct LevelChangerProps {
    void *trigger;              /* 0x00 */
    int nextLevel;              /* 0x04 */
    unsigned int unlockLevel;   /* 0x08 */
} LevelChangerProps;

typedef struct Moby {
    char pad_00[0x30];
    float position[4];          /* 0x30 */
    char pad_40[0x14];
    LevelChangerProps *props;   /* 0x54 */
} Moby;

extern Moby *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);
extern void LEVEL_OnSuccessfulCompletion__Fv(void);
extern void LEVEL_AwardUncollectedBolts__Fv(void);
extern void UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(int level);
extern void GLOBALVARS_SetCanGoToLevel__FUib(unsigned int level, int can);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void LevelChanger_Update__FP4Mobyf(Moby *moby, float dt)
{
    LevelChangerProps *props = moby->props;

    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(props->trigger, g_pActivePlayer->position)) {
        LEVEL_OnSuccessfulCompletion__Fv();
        LEVEL_AwardUncollectedBolts__Fv();
        UPDATE_ChangeToLevelOrMapIfAlreadyCompleted__Fi(props->nextLevel);
        if (props->unlockLevel != 0) {
            GLOBALVARS_SetCanGoToLevel__FUib(props->unlockLevel, 1);
        }
        MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
    }
}
