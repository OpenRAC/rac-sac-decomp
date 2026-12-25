/* PLAYER_PlayerNeedsLevelUp__FP6PLAYER -- 136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player is below the highest power level and has the experience
 * that the next one asks for.
 */

typedef struct {
    char pad_00[0x44];
    int hero; /* 0x44 */
} PLR_VTABLE;

typedef struct {
    char pad_000[0x574];
    const PLR_VTABLE *vtable; /* 0x574 */
    char pad_578[0x1FC];
    int level; /* 0x774 */
} PLAYER;

typedef struct {
    int experience;
    char pad_04[0x30];
} HeroData;

typedef struct {
    char pad_00000[0x198FC];
    HeroData heroes[0]; /* 0x198FC: one per hero, number not known */
} GlobalVars;

typedef struct {
    int level;
    int experience; /* 0x04 */
} HeroPowerLevelData;

extern GlobalVars *pGV;

extern int GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(PLAYER *player);
extern HeroPowerLevelData *GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(PLAYER *player, unsigned int level);

int PLAYER_PlayerNeedsLevelUp__FP6PLAYER(PLAYER *self)
{
    HeroPowerLevelData *next;

    if (self->level < GLOBALVARS_GetPlayerMaxLevel__FP6PLAYER(self) - 1) {
        next = GLOBALVARS_GetHeroPowerLevelDataByLevel__FP6PLAYERUi(self, self->level + 1);
        if (next != 0 && pGV->heroes[self->vtable->hero].experience >= next->experience) {
            return 1;
        }
    }
    return 0;
}
