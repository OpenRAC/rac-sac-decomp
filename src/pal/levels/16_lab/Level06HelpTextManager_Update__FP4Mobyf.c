/* Level06HelpTextManager_Update__FP4Mobyf -- 1636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the help texts of the lab level when the player enters their triggers. One text appears after
 * every 90 seconds spent in its trigger, until the player has carried a box. The texts about the boxes,
 * the computer and the gadget are followed by a reminder, the same text or another one, while the player
 * stays in the trigger and the object is still there, each time after a delay. Also watches the two
 * skill points of the level and awards them. The blocks that run once are the help text macros of the
 * other levels, written out.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct HelpParams {
    const Trigger *triggersA[4];    /* 0x00 */
    Moby *mobysA[4];                /* 0x10 */
    const Trigger *triggersB[3];    /* 0x20 */
    Moby *mobysB[3];                /* 0x2C */
    const Trigger *trigger_38;      /* 0x38 */
    const Trigger *trigger_3C;      /* 0x3C */
    const Trigger *triggersC[2];    /* 0x40 */
    Moby *moby_48;                  /* 0x48 */
    const Trigger *trigger_4C;      /* 0x4C */
} HelpParams;

typedef struct HelpState {
    unsigned char field_00;         /* 0x00: the first skill point is lost */
    unsigned char field_01;         /* 0x01: the second one is lost */
    unsigned char field_02;         /* 0x02: a box was not carried yet */
    char pad_03;
    float timer;                    /* 0x04 */
} HelpState;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int hash;              /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x28];
    unsigned int hash;              /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0xF];
    HelpParams *params;             /* 0x54 */
    HelpState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1F0];
    Moby *carried;                  /* 0x22C */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern unsigned char g_skillPointTempData[];
extern float D_L16_00276D48;
extern float D_L16_00276D4C;
extern float D_L16_00276D50;
extern float D_L16_00276D54;

/* "(-73)" */
extern const char D_L16_002B4C78[];

/* "(-76)" */
extern const char D_L16_002B4C80[];

/* "(-77)" */
extern const char D_L16_002B4C88[];

/* "(-188)" */
extern const char D_L16_002B4C90[];

/* "ht_experiment_wrong" */
extern const char D_L16_002B4C98[];

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
extern unsigned int GLOBAL_GetFlagBit__FUiUc(unsigned int index, unsigned char bit);
extern void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int Level06Computer_IsAlive__Fv(void);
extern int GADGET_PlayerHasGadget__FUi(unsigned int gadget);
extern int Alert_IsPlayerEngaged__Fv(void);

void Level06HelpTextManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpParams *params = self->params;
    HelpState *state = self->state;
    VEC3 *playerPos = &g_pActivePlayer->pos;
    unsigned int i0, i1, i2, i3;

    if (state->field_02) {
        Moby *carried = g_pActivePlayer->carried;

        if (carried != 0 && carried->type->hash == 0x1BC76FC1 && carried->type->forms[carried->form].hash == 0xA3B5C24B) {
            state->field_02 = 0;
        }
    }
    if (state->field_02 && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_4C, &g_pActivePlayer->pos)) {
        state->timer -= dt;
        if (state->timer <= 0.0f) {
            HUDHELP_ForgetHelpWasShown__Fi(-0xC7);
            HUDHELP_showHelp__FPCciUibT3(0, -0xC7, 0xFFFFFFFF, 1, 0);
            state->timer = 90.0f;
        }
    }
    for (i0 = 0; i0 < 4; i0++) {
        do {
            if (!HUDHELP_WasShown__Fi(-73) &&
                TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggersA[i0], playerPos)) {
                do {
                    HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C78, -73, 0xFFFFFFFF, 1, 0);
                } while (0);
            }
        } while (0);
        if (HUDHELP_WasShown__Fi(-73) && (params->mobysA[i0]->flags & 1) &&
            TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggersA[i0], playerPos)) {
            D_L16_00276D48 -= dt;
            if (D_L16_00276D48 < 0.0f) {
                HUDHELP_ForgetHelpWasShown__Fi(-74);
                HUDHELP_showHelp__FPCciUibT3(0, -74, 0xFFFFFFFF, 1, 0);
                D_L16_00276D48 = 50.0f;
            }
        }
    }
    if (Level06Computer_IsAlive__Fv()) {
        for (i1 = 0; i1 < 2; i1++) {
            do {
                if (!HUDHELP_WasShown__Fi(-198) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggersC[i1], playerPos)) {
                    do {
                        HUDHELP_showHelp__FPCciUibT3(0, -198, 0xFFFFFFFF, 1, 0);
                    } while (0);
                }
            } while (0);
            if (HUDHELP_WasShown__Fi(-198) && (params->moby_48->flags & 1) &&
                TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggersC[i1], playerPos)) {
                D_L16_00276D4C -= dt;
                if (D_L16_00276D4C < 0.0f) {
                    HUDHELP_ForgetHelpWasShown__Fi(-198);
                    HUDHELP_showHelp__FPCciUibT3(0, -198, 0xFFFFFFFF, 1, 0);
                    D_L16_00276D4C = 50.0f;
                }
            }
        }
    }
    if (GADGET_PlayerHasGadget__FUi(0xF)) {
        for (i2 = 0; i2 < 3; i2++) {
            const Trigger *const *trigger = &params->triggersB[i2];
            Moby *const *moby = &params->mobysB[i2];

            do {
                if (!HUDHELP_WasShown__Fi(-76) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(*trigger, playerPos)) {
                    do {
                        HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C80, -76, 0xFFFFFFFF, 1, 0);
                    } while (0);
                }
            } while (0);
            do {
                if (HUDHELP_WasShown__Fi(-76) && ((*moby)->flags & 1) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(*trigger, playerPos)) {
                    D_L16_00276D50 -= dt;
                    if (D_L16_00276D50 < 0.0f) {
                        HUDHELP_ForgetHelpWasShown__Fi(-77);
                        do {
                            HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C88, -77, 0xFFFFFFFF, 1, 0);
                        } while (0);
                        D_L16_00276D50 = 50.0f;
                    }
                }
            } while (0);
        }
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->triggersB[0], playerPos) &&
            !GLOBAL_GetFlagBit__FUiUc(0xB2, 0)) {
            GLOBAL_SetFlagBit__FUiUcUc(0xB2, 1, 0);
        }
    } else if (!Alert_IsPlayerEngaged__Fv()) {
        for (i3 = 0; i3 < 3; i3++) {
            const Trigger *const *trigger = &params->triggersB[i3];
            Moby *const *moby = &params->mobysB[i3];

            do {
                if (!HUDHELP_WasShown__Fi(-188) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(*trigger, playerPos)) {
                    do {
                        HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C90, -188, 0xFFFFFFFF, 1, 0);
                    } while (0);
                }
            } while (0);
            do {
                if (HUDHELP_WasShown__Fi(-188) && ((*moby)->flags & 1) &&
                    TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(*trigger, playerPos)) {
                    D_L16_00276D54 -= dt;
                    if (D_L16_00276D54 < 0.0f) {
                        HUDHELP_ForgetHelpWasShown__Fi(-188);
                        do {
                            HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C90, -188, 0xFFFFFFFF, 1, 0);
                        } while (0);
                        D_L16_00276D54 = 50.0f;
                    }
                }
            } while (0);
        }
    }
    if (!HUDHELP_WasShown__Fi(-356) &&
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_3C, &g_pActivePlayer->pos)) {
        HUDHELP_showHelp__FPCciUibT3(D_L16_002B4C98, -356, 0xFFFFFFFF, 0, 0);
    }

    if (g_skillPointTempData[0xC] == 0x80)
        state->field_00 = 1;
    if (g_skillPointTempData[0xD] == 0x80)
        state->field_01 = 1;
    if (g_skillPointTempData[0xD] > 0 && g_skillPointTempData[0xD] < 0x40 && g_skillPointTempData[9] >= 10) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1B, 0xFF, 7);
        g_skillPointTempData[0xD] = 0x40;
    }
    if (g_skillPointTempData[0xC] > 0 && g_skillPointTempData[0xC] < 0x40 &&
        TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger_38, &g_pActivePlayer->pos)) {
        HUD_oneLiner__FPCcUi(0, 0x765);
        GLOBAL_SetFlagBit__FUiUcUc(0x1B, 0xFF, 6);
        g_skillPointTempData[0xC] = 0x40;
    }
}
