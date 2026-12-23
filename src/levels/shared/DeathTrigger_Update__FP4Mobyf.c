/* DeathTrigger_Update__FP4Mobyf -- 236 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Kills the player below the trigger's height or inside its kill volume (outside
 * it when the volume is inverted), unless the safe volume holds the player.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    float matrix[3][4];             /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[5];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[0x14];
    float timer;                    /* 0x70 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct DeathTriggerParams {
    const Moby *killVolume;         /* 0x00 */
    const Moby *safeVolume;         /* 0x04 */
    unsigned char killInside;       /* 0x08 */
    char pad_09[3];
    float killHeight;               /* 0x0C */
} DeathTriggerParams;

extern PLAYER *g_pActivePlayer;
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *volume, const VEC3 *pos);
extern void PLAYER_Kill__FP6PLAYER13PLR_KILL_TYPE(PLAYER *player, int type);

void DeathTrigger_Update__FP4Mobyf(Moby *self, float dt)
{
    DeathTriggerParams *params = self->params;

    if (params->safeVolume != 0
        && TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->safeVolume, &g_pActivePlayer->pos))
        return;

    if (g_pActivePlayer->pos.y < params->killHeight && self->phase == 0)
        PLAYER_Kill__FP6PLAYER13PLR_KILL_TYPE(g_pActivePlayer, 1);

    if (params->killVolume != 0 && self->phase == 0) {
        if (TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->killVolume, &g_pActivePlayer->pos)
            ? params->killInside : !params->killInside) {
            if (self->mode == 0)
                PLAYER_Kill__FP6PLAYER13PLR_KILL_TYPE(g_pActivePlayer, 1);
        }
    }

    if (self->phase != 0)
        self->phase = 0;
}
