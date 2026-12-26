/* func_L01_040F40 -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Callback of a moby of the arena: starts the challenge that was chosen for it, or the
 * first one when none was chosen. When a value of the global variables shows that a
 * challenge is already set, it only changes the state of the moby.
 */

typedef struct SpawnForm {
    unsigned char pad_00[0x20];
    unsigned int formSig;           /* 0x20 */
    unsigned char pad_24[0x10];
} SpawnForm;

typedef struct EnemyInfo {
    unsigned int field_00;
    SpawnForm *forms;               /* 0x04 */
    unsigned int pad_08[10];
    unsigned int typeSig;           /* 0x30 */
} EnemyInfo;

typedef struct Moby {
    unsigned char pad_00[0x40];
    EnemyInfo *info;                /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char state;            /* 0x45 */
    unsigned char pad_46[0x1E];
    unsigned int flag_64 : 1;       /* 0x64 */
    unsigned int counted : 2;       /* the arena counts the death of this enemy */
    unsigned int flags_64 : 29;
} Moby;

typedef struct LevelId {
    int id;
} LevelId;

extern LevelId G_levelId;

typedef struct GlobalVars {
    char pad_000[0xED8];
    int field_ED8;                  /* 0xED8 */
} GlobalVars;

extern GlobalVars *pGV;
extern unsigned char GLOBAL_GetFlag__FUiUc(unsigned int flag, unsigned char mask);
extern void Arena_StartChallenge__FUii(unsigned int challenge, int level);

/* Starts the challenge that was chosen for the arena, unless one is already running. */
void func_L01_040F40(Moby *moby)
{
    int chosen;

    if (pGV->field_ED8 != 0) {
        moby->state = 13;
        return;
    }
    chosen = GLOBAL_GetFlag__FUiUc(0xAC, 0xFF);
    if (chosen != 0) {
        Arena_StartChallenge__FUii(chosen - 1, G_levelId.id);
    } else {
        Arena_StartChallenge__FUii(0, G_levelId.id);
    }
}
