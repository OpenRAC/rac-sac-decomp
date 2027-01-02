/* OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0 -- 820 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Counts a killed enemy and its points, then awards and announces the bonuses
 * for quick successive kills made by the player or by the second attacker type.
 */

typedef struct VEC3 { float x, y, z; } __attribute__((aligned(16))) VEC3;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                        /* 0x30 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                         /* 0x40 */
    char pad_44[0x14];
    void *state;                            /* 0x58 */
} Moby;

typedef struct OperaTicketState {
    int unk_00;                             /* 0x00 */
    int kills;                              /* 0x04 */
    int points;                             /* 0x08 */
    float gadgetKillTime;                   /* 0x0C */
    float playerKillTime;                   /* 0x10 */
    unsigned int gadgetKillCount;           /* 0x14 */
    unsigned int playerKillCount;           /* 0x18 */
    float comboTime;                        /* 0x1C */
    unsigned int comboCount;                /* 0x20 */
    int comboFlags;                         /* 0x24 */
} OperaTicketState;

typedef struct OperaTicketType {
    char pad_00[0xC];
    Moby *manager;                          /* 0x0C */
} OperaTicketType;

typedef struct OperaEnemyEntry {
    unsigned int key;                       /* 0x00 */
    int points;                             /* 0x04 */
} OperaEnemyEntry;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
} PLAYER;

extern OperaTicketType *D_L18_002144F4;
extern PLAYER *g_pActivePlayer;
extern VEC3 g_zeroVec3;
extern char *GetStr__Fi(int id);
extern int sprintf(char *out, const char *format, ...);
extern OperaEnemyEntry *OperaTicketManager_GetEnemyConfig__FUi(unsigned int key);
extern int OperaTicketManager_AwardPoints__Fib(int points, int scaleByVerse);
extern int OperaTicketManager_GetDiminishingReturnsPoints__FiPUi(int points, unsigned int *count);
extern void OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(const char *text, const VEC3 *offset, unsigned int color, Moby *target);

void OperaTicketManager_NotifyEnemyKilled__FP4Moby14MobyDamageTypeT0(Moby *enemy, int damageType, Moby *attacker)
{
    OperaTicketState *state = D_L18_002144F4->manager->state;
    OperaEnemyEntry *config = OperaTicketManager_GetEnemyConfig__FUi(enemy->type->id);
    int points;
    VEC3 offset;
    char text[64];
    char gadgetText[64];

    if (config == 0) {
        return;
    }
    points = OperaTicketManager_AwardPoints__Fib(config->points, 1);
    if (attacker->type->id == 0x834E36AA) {
        return;
    }
    state->unk_00 = 0;
    state->kills++;
    state->points += points;
    if (damageType == 2 && attacker == g_pActivePlayer->moby) {
        state->gadgetKillTime = 0.0f;
        if (state->playerKillTime <= 1.0f) {
            int bonus = OperaTicketManager_AwardPoints__Fib(OperaTicketManager_GetDiminishingReturnsPoints__FiPUi(200, &state->playerKillCount), 1);

            offset.x = g_zeroVec3.x;
            offset.y = g_zeroVec3.y + 3.0f;
            offset.z = g_zeroVec3.z;
            sprintf(text, "%s  %+i", GetStr__Fi(0x7CB), bonus);
            OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFFFF9999, g_pActivePlayer->moby);
            state->playerKillTime = 100.0f;
        }
        state->comboTime = 0.0f;
        state->comboFlags = 1;
    } else if (attacker->type->id == 0xA05EB178) {
        state->playerKillTime = 0.0f;
        if (state->gadgetKillTime <= 1.5f) {
            int bonus = OperaTicketManager_AwardPoints__Fib(OperaTicketManager_GetDiminishingReturnsPoints__FiPUi(1000, &state->gadgetKillCount), 1);

            offset.x = g_zeroVec3.x;
            offset.y = g_zeroVec3.y + 3.0f;
            offset.z = g_zeroVec3.z;
            sprintf(gadgetText, "%s  %+i", GetStr__Fi(0x7CC), bonus);
            OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(gadgetText, &offset, 0xFFFF9999, g_pActivePlayer->moby);
            state->gadgetKillTime = 100.0f;
        }
        if ((state->comboFlags & 2) && state->comboTime <= 3.5f) {
            int bonus = OperaTicketManager_AwardPoints__Fib(OperaTicketManager_GetDiminishingReturnsPoints__FiPUi(5000, &state->comboCount), 1);

            offset.x = g_zeroVec3.x;
            offset.y = g_zeroVec3.y + 3.0f;
            offset.z = g_zeroVec3.z;
            sprintf(text, "%s  %+i", GetStr__Fi(0x7CE), bonus);
            OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &offset, 0xFFFF9999, g_pActivePlayer->moby);
            state->comboFlags = 0;
            state->comboTime = 100.0f;
        }
    }
}
