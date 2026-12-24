/* Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3 -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves an enemy to a new threat level: resets its timer, notes where to look
 * and shows the notification. The highest level also breaks the hero's cover.
 * Level 0 has an empty case of its own: the original tests for it separately,
 * then only stores the level, as for an unknown one.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                    /* 0x30 */
} Moby;

typedef struct Alert_Data {
    int timer;                   /* 0x00 */
    float touchTime;             /* 0x04 */
    float targetX;               /* 0x08 */
    float targetZ;               /* 0x0C */
    int level;                   /* 0x10 */
} Alert_Data;

extern struct CLANK *g_pActivePlayer;
extern VEC3 g_zeroVec3;

extern void Alert_AddNotification__FP4MobyQ217AlertNotification4Type(Moby *moby, int type);
extern void CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(struct CLANK *clank, Moby *moby,
                                                                     int frames, int force,
                                                                     const VEC3 *offset);
extern void HoloDisguise_Destroy__Fv(void);
extern void CLANKSTEALTH_BreakStealth__Fv(void);

static __inline__ float Lerp(float from, float to, float t)
{
    return from * (1.0f - t) + to * t;
}

void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(
    Moby *alert, Moby *enemy, Alert_Data *data, int level, const VEC3 *pos)
{
    switch (level) {
    case 0:
        break;
    case 1:
        data->timer = 0;
        break;
    case 2:
        data->targetX = Lerp(enemy->pos.x, pos->x, 0.75f);
        data->targetZ = Lerp(enemy->pos.z, pos->z, 0.75f);
        data->timer = 0;
        Alert_AddNotification__FP4MobyQ217AlertNotification4Type(enemy, 1);
        break;
    case 3:
        Alert_AddNotification__FP4MobyQ217AlertNotification4Type(enemy, 0);
        CLANK_RegisterInterestingObject__FP5CLANKP4MobyibPC4VEC3(g_pActivePlayer, enemy, 30, 1,
                                                                &g_zeroVec3);
        HoloDisguise_Destroy__Fv();
        data->timer = 0;
        CLANKSTEALTH_BreakStealth__Fv();
        break;
    }
    data->level = level;
}
