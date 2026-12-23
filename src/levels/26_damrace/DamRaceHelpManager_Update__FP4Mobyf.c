/* DamRaceHelpManager_Update__FP4Mobyf -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows the help texts of the dam race as the player reaches their places, and
 * counts the barrel rolls made in the skill point area.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;
typedef struct VehicleSection VehicleSection;

typedef struct HoverCarState {
    char pad_00[0x1E];
    unsigned char landed;           /* 0x1E */
} HoverCarState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x18];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

/* A trigger that counts only while its road section is the current one. */
typedef struct SectionTrigger {
    VehicleSection *section;        /* 0x00 */
    const Trigger *trigger;         /* 0x04 */
} SectionTrigger;

typedef struct RaceHelpParams {
    SectionTrigger fire;            /* 0x00 */
    SectionTrigger alley;           /* 0x08 */
    const Moby *formation;          /* 0x10 */
    SectionTrigger rollJump;        /* 0x14 */
    SectionTrigger bigJump;         /* 0x1C */
} RaceHelpParams;

typedef struct SkillPointTempData {
    char pad_00[8];
    unsigned char rolls;            /* 0x08 */
    char pad_09[3];
    unsigned char attempt;          /* 0x0C */
} SkillPointTempData;

#define ATTEMPT_OVER 0x80

extern VehicleSection *g_vsPCurrentSection;
extern Moby *g_cvPMoby;
extern SkillPointTempData g_skillPointTempData;
extern const char D_L26_00235748[]; /* "ht_use_triangle_to_fire" */
extern const char D_L26_00235760[]; /* "ht_two_wheels_alley" */
extern const char D_L26_00235778[]; /* "ht_two_wheels_avoid_missile" */
extern const char D_L26_00235798[]; /* "ht_big_jump" */

extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_WasShown__Fi(int id);
extern int VehicleFormation_IsActive__FPC4Moby(const Moby *formation);
extern int ClankHoverCar_IsRolling__FP4Moby(Moby *car);

#define SHOW_HELP(text, id, once)                                       \
    do {                                                                \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, once, 0);    \
    } while (0)

#define PLAYER_IN(area)                                                 \
    (g_vsPCurrentSection == (area).section                              \
     && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3((area).trigger, &g_cvPMoby->pos))

void DamRaceHelpManager_Update__FP4Mobyf(Moby *self, float dt)
{
    RaceHelpParams *params = self->params;

    if (PLAYER_IN(params->fire))
        SHOW_HELP(D_L26_00235748, -0x90, 1);
    if (PLAYER_IN(params->alley))
        SHOW_HELP(D_L26_00235760, -0x92, 1);
    if (!HUDHELP_WasShown__Fi(-0x91) && VehicleFormation_IsActive__FPC4Moby(params->formation))
        SHOW_HELP(D_L26_00235778, -0x91, 1);
    if (PLAYER_IN(params->bigJump))
        SHOW_HELP(D_L26_00235798, -0x191, 0);

    if (g_skillPointTempData.attempt >= 1 && g_skillPointTempData.attempt < 0x40) {
        if (PLAYER_IN(params->rollJump)) {
            Moby *car = g_cvPMoby;

            if (ClankHoverCar_IsRolling__FP4Moby(car))
                g_skillPointTempData.rolls++;
            else if (((HoverCarState *)car->state)->landed)
                g_skillPointTempData.attempt = ATTEMPT_OVER;
        }
    } else if (g_skillPointTempData.attempt == ATTEMPT_OVER) {
        if (g_vsPCurrentSection != params->rollJump.section)
            g_skillPointTempData.attempt = 1;
    }
}
