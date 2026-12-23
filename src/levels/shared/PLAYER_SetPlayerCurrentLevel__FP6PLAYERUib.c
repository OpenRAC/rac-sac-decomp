/* PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib -- 244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Selects the player's current level entry, unless it is already current and the
 * force flag is clear, caches its power in the player record and raises the
 * stored experience of the current class when it is below the entry's.
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_04C070.c.
 */

typedef struct PlayerClass {
    char pad_00[0x44];
    int index;                      /* 0x44 */
} PlayerClass;

typedef struct PLAYER {
    char pad_000[0x274];
    float power;                    /* 0x274 */
    float maxPower;                 /* 0x278 */
    char pad_27C[0x2F8];
    PlayerClass *playerClass;       /* 0x574 */
    char pad_578[0x1FC];
    unsigned int level;             /* 0x774 */
} PLAYER;

typedef struct HeroPowerLevel {
    int level;                      /* 0x00 */
    int experience;                 /* 0x04 */
    int power;                      /* 0x08 */
} HeroPowerLevel;

typedef struct ClassProgress {
    int experience;                 /* 0x00 */
    char pad_04[0x30];
} ClassProgress;

typedef struct GlobalVars {
    char pad_00000[0x198FC];
    ClassProgress progress[4];      /* 0x198FC */
} GlobalVars;

extern struct {
    GlobalVars *ptr;
} pGV;
extern HeroPowerLevel *GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(PLAYER *player, unsigned int level);
extern int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player);

int PLAYER_SetPlayerCurrentLevel__FP6PLAYERUib(PLAYER *self, unsigned int level, int force)
{
    HeroPowerLevel *entry;
    HeroPowerLevel *next;

    if (!force && self->level == level)
        return 0;
    entry = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(self, level);
    if (entry == 0)
        return 0;
    if (entry->level >= GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(self))
        return 0;
    next = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(self, entry->level + 1);
    self->power = entry->power;
    self->maxPower = entry->power;
    self->level = entry->level;
    if (pGV.ptr->progress[self->playerClass->index].experience < entry->experience || (next != 0 && next->experience < entry->experience))
        pGV.ptr->progress[self->playerClass->index].experience = entry->experience;
    return 1;
}
