/* ArenaEnemyFallToDeath_Update__FP4Mobyf -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys every enemy of the wave that has fallen into one of the triggers and gives
 * the player the experience for it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct Trigger;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos; /* 0x30 */
    char pad_3C[0x18];
    struct FallToDeathParams *params; /* 0x54 */
    struct WaveEntry *state; /* 0x58 */
} Moby;

typedef struct FallToDeathParams {
    struct Trigger *triggers[8]; /* 0x00 */
    Moby *wave; /* 0x20 */
} FallToDeathParams;

typedef struct WaveEntry {
    Moby *enemy; /* 0x00 */
    char pad_04[0x1C];
} WaveEntry;

typedef struct PLAYER {
    char pad_000[0x344];
    int gadget; /* 0x344 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const struct Trigger *trigger, const VEC3 *point);
extern int GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(PLAYER *player, unsigned int gadget, Moby *moby, int info);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ WaveEntry *GetEntry(WaveEntry *entries, int i)
{
    return &entries[i];
}

void ArenaEnemyFallToDeath_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    FallToDeathParams *params = self->params;
    Moby *wave = params->wave;
    int i;
    int j;

    for (i = 0; i < 12; i++) {
        Moby *enemy = GetEntry(wave->state, i)->enemy;

        if (enemy != 0) {
            for (j = 0; j < 8; j++) {
                if (params->triggers[j] != 0 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggers[j], &enemy->pos)) {
                    GU_GiveGadgetXP__FP6PLAYERUiP4Moby10DamageInfo(g_pActivePlayer, g_pActivePlayer->gadget, enemy, 3);
                    MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
                    break;
                }
            }
        }
    }
}
