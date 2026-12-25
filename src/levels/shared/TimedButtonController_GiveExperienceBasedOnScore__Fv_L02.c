/* TimedButtonController_GiveExperienceBasedOnScore__Fv -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives experience for the rhythm segment of this level: the base value of the
 * segment, scaled by the square root of the score against the best possible one,
 * and by 1.3 in replay mode.
 */

extern int D_L02_00349414;
extern unsigned int D_L02_0034942C;
extern float D_L02_0024A818[];
extern float sqrtf(float x);
extern unsigned int TimedButtonController_GetCurrentSegmentId__Fv(void);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void MOBY_GiveXP__Fi(int amount);

void TimedButtonController_GiveExperienceBasedOnScore__Fv(void)
{
    float experience = D_L02_0024A818[TimedButtonController_GetCurrentSegmentId__Fv()];
    float best = ((float)((D_L02_0034942C - 20) * 20) + 210.0f) * 100.0f;
    float ratio = (float)D_L02_00349414 / best;
    int replay;
    float bonus;

    experience *= sqrtf(ratio) * 0.4f + 0.6f;
    replay = GLOBALVARS_IsInReplayMode__Fv();
    bonus = 1.0f;
    if (replay) {
        bonus = 1.3f;
    }
    MOBY_GiveXP__Fi((int)(experience * bonus));
}
