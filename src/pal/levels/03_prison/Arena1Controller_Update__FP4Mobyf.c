/* Arena1Controller_Update__FP4Mobyf -- 1800 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the prison arena: starts the chosen challenge, brings the elevator to
 * the floor, spawns the waves in random cells, offers the missing gadgets
 * after a win and cleans up at the end. It also tracks two skill points.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

struct Moby;
struct PLAYER;

/* One enemy slot of a spawner. */
typedef struct EnemySlot {
    struct Moby *enemy;             /* 0x00 */
    char pad_04[0x16];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} EnemySlot;

typedef struct SkillPointData {
    char pad_00[8];
    unsigned char count[4];         /* 0x08 */
    unsigned char state[4];         /* 0x0C */
} SkillPointData;

typedef struct CellCollectionParams {
    void *data[18];                 /* 0x00 */
    struct Moby *cells[18];         /* 0x48 */
} CellCollectionParams;

typedef struct HazardParams {
    unsigned int screwDamage[3];    /* 0x00 */
    unsigned char fanOn;            /* 0x0C */
    unsigned char fanMode;          /* 0x0D */
} HazardParams;

typedef struct WaveParams {
    char pad_00[0x10];
    struct Moby *hazards;           /* 0x10 */
} WaveParams;

typedef struct FloorLinks {
    struct Moby *unk_00;            /* 0x00 */
    struct Moby *cells;             /* 0x04 */
} FloorLinks;

typedef struct ControllerParams {
    struct Moby *waves[8];          /* 0x00 */
    struct Moby *triggers[8];       /* 0x20 */
    FloorLinks floors[3];           /* 0x40 */
    struct Moby *cellblock;         /* 0x58 */
    struct Moby *fan;               /* 0x5C */
    struct Moby *spawner;           /* 0x60 */
} ControllerParams;

typedef struct ControllerState {
    unsigned int challenge;         /* 0x00 */
    struct Moby *wave;              /* 0x04 */
} ControllerState;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float time;                     /* 0x70 */
} Moby;

extern SkillPointData g_skillPointTempData;
extern struct PLAYER *g_pActivePlayer;
extern unsigned char D_L03_00294880;
extern char D_L03_00294888[];

extern int rand(void);
extern int sprintf(char *out, const char *format, ...);
extern char *GetStr__Fi(int id);
extern int PLAYER_CanHeal__FP6PLAYER(struct PLAYER *player);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern unsigned int GADGET_GetCurrentPowerLevel__FUi(unsigned int gadget);
extern int GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(unsigned int gadget, int status, int flag);
extern void CONTROLLER_SetActiveContext__FUi(unsigned int context);
extern void WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(struct PLAYER *player, char *out, unsigned int gadget,
    unsigned int level, int full, unsigned int size);
extern void HUDDIAG_Show__FUiPcN21(unsigned int kind, char *text, char *first, char *second);
extern int HUDDIAG_GetLastInput__Fv(void);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern void Arena_PreCalcXPForChallenge__FP4Moby(Moby *wave);
extern void Arena_PreCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern void Arena_ReCalcRoundsForChallenge__FP4Moby(Moby *wave);
extern Moby *Arena_UpdateWait__FP4MobyN20b(Moby *self, Moby *wave, Moby *spawner, int flag);
extern void Arena_DefaultUpdateState__FP4MobyT0(Moby *self, Moby *wave);
extern void ArenaFailureTrigger_StartChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_EndChallenge__FP4MobyT0(Moby *trigger, Moby *controller);
extern void ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(Moby *trigger, int index,
    int (*condition)(Moby *));
extern int Arena1Controller_HunterMode__FP4Moby(Moby *self);
extern unsigned int ArenaWave_GetEnemyWaveCount__FP4Moby(Moby *wave);
extern Moby *ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(Moby *wave, unsigned int index, Moby *spawner, Moby *cell,
    void *data);
extern int Arena1CellblockCtrl_GoToNewFloor__FP4Moby(Moby *self);
extern int Arena1CellblockCtrl_Stop__FP4Moby(Moby *self);
extern unsigned int Arena1CellblockCtrl_GetCurrentFloor__FP4Moby(Moby *self);
extern void Arena1CellblockCtrl_SetScrewDamage__FP4MobyUiUiUi(Moby *self, unsigned int first, unsigned int second,
    unsigned int third);
extern void Arena1Fan_Reset__FP4Moby(Moby *self);
extern void Arena1Fan_Start__FP4Moby13Arena1FanMode(Moby *self, int mode);
extern void Arena1Fan_Stop__FP4Moby(Moby *self);

static __inline__ EnemySlot *Slot(Moby *spawner, int index)
{
    return &((EnemySlot *)spawner->state)[index];
}

static __inline__ int IsSkillPointActive(int index)
{
    return (unsigned int)(g_skillPointTempData.state[index] - 1) < 0x3F;
}

static __inline__ void StartSkillPoint(int index)
{
    if (!GLOBAL_GetFlagBit__FUiUc(0x18, index + 4)) {
        g_skillPointTempData.state[index] = 1;
        g_skillPointTempData.count[index] = 0;
    }
}

static __inline__ void AwardSkillPoint(int index)
{
    HUD_oneLiner__FPCcUi(0, 0x765);
    GLOBAL_SetFlagBit__FUiUcUc(0x18, 0xFF, index + 4);
    g_skillPointTempData.state[index] = 0x40;
}

/* Offers a gadget the player does not own; returns the player's answer. */
static __inline__ int OfferGadget(unsigned int gadget)
{
    char name[0x80];
    struct PLAYER *player;

    CONTROLLER_SetActiveContext__FUi(0x800);
    player = g_pActivePlayer;
    WEAPON_GetWeaponName__FP6PLAYERPcUiUibUi(player, name, gadget, GADGET_GetCurrentPowerLevel__FUi(gadget), 0,
        sizeof(name));
    sprintf(D_L03_00294888, GetStr__Fi(0x3F4), name);
    HUDDIAG_Show__FUiPcN21(1, D_L03_00294888, GetStr__Fi(0x71F), 0);
    return HUDDIAG_GetLastInput__Fv();
}

void Arena1Controller_Update__FP4Mobyf(Moby *self, float dt)
{
    ControllerParams *params = self->params;
    ControllerState *state = self->state;

    if (IsSkillPointActive(0) && PLAYER_CanHeal__FP6PLAYER(g_pActivePlayer)) {
        g_skillPointTempData.state[0] = 0x80;
    }
    if (IsSkillPointActive(1) && g_skillPointTempData.count[1] >= 5) {
        AwardSkillPoint(1);
    }
    switch (self->mode) {
    case 3:
        state->challenge = self->phase;
        state->wave = params->waves[state->challenge];
        Arena_PreCalcXPForChallenge__FP4Moby(state->wave);
        Arena_PreCalcRoundsForChallenge__FP4Moby(state->wave);
        Arena_ReCalcRoundsForChallenge__FP4Moby(state->wave);
        Arena1CellblockCtrl_GoToNewFloor__FP4Moby(params->cellblock);
        self->mode = 4;
        if (params->fan != 0) {
            Arena1Fan_Reset__FP4Moby(params->fan);
        }
        if (params->triggers[state->challenge] != 0) {
            ArenaFailureTrigger_StartChallenge__FP4MobyT0(params->triggers[state->challenge], self);
            ArenaFailureTrigger_AddSpecialCondition__FP4MobyiPFP4Moby_b(params->triggers[state->challenge], 0,
                Arena1Controller_HunterMode__FP4Moby);
        }
        if (state->challenge == 4) {
            StartSkillPoint(0);
        }
        StartSkillPoint(1);
        D_L03_00294880 = 0;
        break;
    case 4:
        self->mode = 14;
        break;
    case 14:
        if (Arena1CellblockCtrl_Stop__FP4Moby(params->cellblock)) {
            Moby *cells[18];
            void *data[18];
            unsigned int floor = Arena1CellblockCtrl_GetCurrentFloor__FP4Moby(params->cellblock);
            Moby *collection = 0;
            int cellsLeft;
            unsigned int count;
            unsigned int i;

            switch (floor) {
            case 1:
                collection = params->floors[0].cells;
                break;
            case 2:
                collection = params->floors[1].cells;
                break;
            case 3:
                collection = params->floors[2].cells;
                break;
            }
            cellsLeft = 18;
            {
                unsigned int cell;

                for (cell = 0; cell < 18; cell++) {
                    cells[cell] = ((CellCollectionParams *)collection->params)->cells[cell];
                    data[cell] = ((CellCollectionParams *)collection->params)->data[cell];
                }
            }
            count = ArenaWave_GetEnemyWaveCount__FP4Moby(state->wave);
            for (i = 0; i < count; i++) {
                int pick = cellsLeft != 0 ? rand() % cellsLeft : 0;

                ArenaWave_SpawnEnemy__FP4MobyUiT0T0Pv(state->wave, i, params->spawner, cells[pick], data[pick]);
                cellsLeft--;
                cells[pick] = cells[cellsLeft];
                data[pick] = data[cellsLeft];
            }
            {
                Moby *hazards = ((WaveParams *)state->wave->params)->hazards;

                if (hazards != 0) {
                    if (params->fan != 0) {
                        if (((HazardParams *)hazards->params)->fanOn) {
                            Arena1Fan_Start__FP4Moby13Arena1FanMode(params->fan,
                                ((HazardParams *)hazards->params)->fanMode);
                        } else {
                            Arena1Fan_Stop__FP4Moby(params->fan);
                        }
                    }
                    Arena1CellblockCtrl_SetScrewDamage__FP4MobyUiUiUi(params->cellblock,
                        ((HazardParams *)hazards->params)->screwDamage[0],
                        ((HazardParams *)hazards->params)->screwDamage[1],
                        ((HazardParams *)hazards->params)->screwDamage[2]);
                }
            }
            self->mode = 5;
            self->time = 10.0f;
        }
        break;
    case 5:
        self->time -= dt;
        if (self->time <= 0.0f) {
            Moby *wave;
            Moby *next;

            self->time = 0.0f;
            Arena1CellblockCtrl_GoToNewFloor__FP4Moby(params->cellblock);
            wave = state->wave;
            next = Arena_UpdateWait__FP4MobyN20b(self, wave, params->spawner, 1);
            state->wave = next;
            if (wave != 0 && wave != next && next != 0) {
                Arena_ReCalcRoundsForChallenge__FP4Moby(next);
            }
        }
        break;
    case 10:
        D_L03_00294880 = 0;
        if (IsSkillPointActive(0)) {
            AwardSkillPoint(0);
        }
        self->time += 1.0f;
        if (state->challenge == 0 && self->time >= 44.0f) {
            if (!GADGET_PlayerHasGadget__FUi(3)) {
                if (OfferGadget(3) != 1) {
                    return;
                }
                GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(3, 1, 1);
            }
            if (!GADGET_PlayerHasGadget__FUi(6)) {
                if (OfferGadget(6) != 1) {
                    return;
                }
                GADGET_SetGadgetOwnershipStatus__FUi24eGADGET_OWNERSHIP_STATUSb(6, 1, 1);
            }
        }
        /* fall through */
    case 11:
        Arena1Fan_Stop__FP4Moby(params->fan);
        if (params->triggers[state->challenge] != 0) {
            ArenaFailureTrigger_EndChallenge__FP4MobyT0(params->triggers[state->challenge], self);
        }
        break;
    case 6:
    case 7:
    case 8: {
        int i;

        self->time = 0.0f;
        for (i = 0; i < 12; i++) {
            Moby *enemy = Slot(params->spawner, i)->enemy;

            if (enemy != 0 && (enemy->flags & 1)) {
                MOBY_DestroyMoby__FP4MobybN21(enemy, 1, 1, 1);
            }
        }
        break;
    }
    }
    Arena_DefaultUpdateState__FP4MobyT0(self, state->wave);
}
