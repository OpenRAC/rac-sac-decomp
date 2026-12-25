/* FinalCredits_MovieFinishedCB__FPv -- 28 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the state of the giant battle to 3 when the credits movie has ended.
 */

typedef struct GiantBattle {
    char pad_00000[0x44040];
    int state; /* 0x44040 */
} GiantBattle;

extern GiantBattle g_gcs;

static __inline__ void SetState(GiantBattle *battle, int state)
{
    battle->state = state;
}

void FinalCredits_MovieFinishedCB__FPv(void *data)
{
    SetState(&g_gcs, 3);
}
