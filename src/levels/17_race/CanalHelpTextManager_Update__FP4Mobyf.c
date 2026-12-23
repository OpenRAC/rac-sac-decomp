/* CanalHelpTextManager_Update__FP4Mobyf -- 460 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the help texts of the canal race when the vehicle enters the trigger of
 * the matching track section.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby Moby;
typedef struct Trigger Trigger;

/* A help text is due inside a trigger, while its section is the current one. */
typedef struct HelpArea {
    Moby *section;                  /* 0x00 */
    Trigger *trigger;               /* 0x04 */
} HelpArea;

typedef struct HelpTextParams {
    HelpArea torpedoes;             /* 0x00 */
    HelpArea hydrofoilMine;         /* 0x08 */
    HelpArea unk_10;                /* 0x10 */
    HelpArea magnetMines;           /* 0x18 */
    HelpArea bigJump;               /* 0x20 */
} HelpTextParams;

typedef struct HelpTextState {
    unsigned char mineShown;        /* 0x00 */
} HelpTextState;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    HelpTextParams *params;         /* 0x54 */
    HelpTextState *state;           /* 0x58 */
};

extern Moby *g_vsPCurrentSection;
extern Moby *g_cvPMoby;
extern int VehicleSectionEnder_IsEnding__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int a, int b);
extern int HUDHELP_ForgetHelpWasShown__Fi(int id);

/* Shows a help text until it is replaced. */
#define SHOW_HELP(text, id, priority) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, priority, 0); \
    } while (0)

void CanalHelpTextManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpTextParams *params = self->params;
    HelpTextState *state = self->state;

    if (params->torpedoes.trigger != 0 && params->torpedoes.section != 0
        && g_vsPCurrentSection == params->torpedoes.section
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->torpedoes.trigger, &g_cvPMoby->pos)) {
        SHOW_HELP("ht_fire_torpedoes", -0x94, 1);
    }
    if (!state->mineShown && params->hydrofoilMine.trigger != 0 && params->hydrofoilMine.section != 0
        && g_vsPCurrentSection == params->hydrofoilMine.section
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->hydrofoilMine.trigger, &g_cvPMoby->pos)) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x95);
        SHOW_HELP("ht_hydrofoil_mine", -0x95, 1);
        state->mineShown = 1;
    }
    if (params->magnetMines.trigger != 0 && params->magnetMines.section != 0
        && !VehicleSectionEnder_IsEnding__Fv()
        && g_vsPCurrentSection == params->magnetMines.section
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->magnetMines.trigger, &g_cvPMoby->pos)) {
        SHOW_HELP("ht_magnet_mines", -0x166, 0);
    }
    if (params->bigJump.trigger != 0 && params->bigJump.section != 0
        && g_vsPCurrentSection == params->bigJump.section
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->bigJump.trigger, &g_cvPMoby->pos)) {
        SHOW_HELP("ht_big_jump", -0x191, 0);
    }
}
