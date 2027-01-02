/* OperaTicketManager_NotifySandbagExploded__FPP4MobyUi -- 352 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Awards the points of all enemies hit by a sandbag, multiplied by their number,
 * shows them over the player and notes an early hit.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0xC];
    Moby *mobys;                /* 0x0C */
    char pad_10[0x20];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TicketManagerState {
    char pad_00[0x1C];
    float time;                 /* 0x1C */
    char pad_20[4];
    int flags;                  /* 0x24 */
} TicketManagerState;

struct Moby {
    char pad_00[0x40];
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    TicketManagerState *state;  /* 0x58 */
};

typedef struct EnemyConfig {
    unsigned int typeId;        /* 0x00 */
    int points;                 /* 0x04 */
} EnemyConfig;

typedef struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                 /* 0x260 */
} PLAYER;

#define SANDBAG_TEXT 0x7CD

extern MobyType *D_L18_002144F4;
extern const char D_L18_0024D190[]; /* "%s  %+i" */
extern VEC3 g_zeroVec3;
extern PLAYER *g_pActivePlayer;

extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern EnemyConfig *OperaTicketManager_GetEnemyConfig__FUi(unsigned int typeId);
extern int OperaTicketManager_AwardPoints__Fib(int points, int multiply);
extern void OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(const char *text, const VEC3 *pos, unsigned int color, Moby *owner);
extern void OperaTicketManager_ResetMonsterKill__Fv(void);

void OperaTicketManager_NotifySandbagExploded__FPP4MobyUi(Moby **enemies, unsigned int count)
{
    if (count != 0) {
        TicketManagerState *state = D_L18_002144F4->mobys->state;
        int points = 0;
        unsigned int i;
        VEC3 pos;
        char text[64];

        for (i = 0; i < count; i++) {
            points += OperaTicketManager_GetEnemyConfig__FUi(enemies[i]->type->id)->points;
        }
        points = OperaTicketManager_AwardPoints__Fib(points * count, 1);

        pos.x = g_zeroVec3.x;
        pos.y = g_zeroVec3.y + 3.0f;
        pos.z = g_zeroVec3.z;
        sprintf(text, D_L18_0024D190, GetStr__Fi(SANDBAG_TEXT), points);
        OperaTicketManager_AddFloatingText__FPCcPC4VEC3UiP4Moby(text, &pos, 0xFFFF9999, g_pActivePlayer->moby);
        OperaTicketManager_ResetMonsterKill__Fv();

        if ((state->flags & 1) && state->time <= 3.5f) {
            state->flags |= 2;
        }
    }
}
