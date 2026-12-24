/* CanActivate__18JackHenchbotLaunch -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether Jack can launch henchbots: fewer than eight of the twelve slots are
 * in use and the player's distance lies within the range of the bomb attack.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LaunchSlot {
    void *moby;                 /* 0x00 */
    char pad_04[0x1C];
} LaunchSlot;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x18];
    void *params;               /* 0x54 */
    void *state;                /* 0x58 */
} Moby;

typedef struct JackParams {
    char pad_00[0x34];
    Moby *controller;           /* 0x34 */
} JackParams;

typedef struct ControllerParams {
    char pad_00[0x08];
    Moby *launcher;             /* 0x08 */
} ControllerParams;

typedef struct StateOwner {
    char pad_00[0x10];
    Moby *moby;                 /* 0x10 */
} StateOwner;

typedef struct JackHenchbotLaunch {
    int field_00;
    StateOwner *owner;          /* 0x04 */
} JackHenchbotLaunch;

typedef struct AttackConfig {
    float minRange;             /* 0x00 */
    float maxRange;             /* 0x04 */
    float margin;               /* 0x08 */
} AttackConfig;

typedef struct PLAYER {
    char pad_00[0x2A4];
    unsigned int enemyTarget;   /* 0x2A4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern float ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(unsigned int index, const VEC3 *point);
extern AttackConfig *JackShared_GetBombAttackConfig__Fv(void);

static __inline__ unsigned int CountUsed(const LaunchSlot *slots)
{
    unsigned int used = 0;
    unsigned int i;

    for (i = 0; i < 12; i++) {
        if (slots[i].moby != 0)
            used++;
    }
    return used;
}

static __inline__ int IsInRange(float distSq, const AttackConfig *config)
{
    float nearest = config->minRange - config->margin;
    float farthest;

    if (nearest * nearest < distSq) {
        farthest = config->maxRange + config->margin;
        if (distSq < farthest * farthest)
            return 1;
    }
    return 0;
}

int CanActivate__18JackHenchbotLaunch(JackHenchbotLaunch *self)
{
    Moby *moby = self->owner->moby;
    JackParams *params = moby->params;
    ControllerParams *controller = params->controller->params;
    float distSq;

    if (CountUsed(controller->launcher->state) >= 8)
        return 0;
    distSq = ENEMYTARGET_GetTargetDistSq__FUiPC4VEC3(g_pActivePlayer->enemyTarget, &moby->pos);
    return IsInRange(distSq, JackShared_GetBombAttackConfig__Fv());
}
