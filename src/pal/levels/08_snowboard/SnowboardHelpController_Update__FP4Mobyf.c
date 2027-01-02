/* SnowboardHelpController_Update__FP4Mobyf -- 436 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Shows the help messages of the snowboard level when the player reaches the
 * places, or the situations, they belong to.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct SnowboardHelpParams {
    int minesSection;                       /* 0x00 */
    const void *minesTrigger;               /* 0x04 */
    struct Moby *formation;                 /* 0x08 */
    char pad_0C[8];
    const void *caveTriggers[2];            /* 0x14 */
} SnowboardHelpParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    char pad_47[0xD];
    SnowboardHelpParams *params;            /* 0x54 */
    char pad_58[0x18];
    float timer;                            /* 0x70 */
} Moby;

extern Moby *g_cvPMoby;
extern int g_vsPCurrentSection;
extern const char D_L08_00223838[];
extern const char D_L08_00223850[];
extern const char D_L08_00223868[];
extern const char D_L08_00223880[];
extern const char D_L08_00223890[];

extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);
extern int HUDHELP_WasShown__Fi(int id);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern int VehicleFormation_IsActive__FPC4Moby(const Moby *formation);
extern int SnowboardHelpController_IsInBigAir__FPC4VEC3(const VEC3 *pos);

#define SHOW_HELP(text, id, once) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, once, 0); \
    } while (0)

void SnowboardHelpController_Update__FP4Mobyf(Moby *self, float dt)
{
    SnowboardHelpParams *params;
    const VEC3 *pos;

    if (self->mode != 0) {
        self->mode = 0;
        SHOW_HELP(D_L08_00223838, -0x7F, 1);
    }
    params = self->params;
    if (g_vsPCurrentSection == params->minesSection && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->minesTrigger, &g_cvPMoby->pos)) {
        SHOW_HELP(D_L08_00223850, -0x7E, 1);
    }
    if (!HUDHELP_WasShown__Fi(-0x8E) && VehicleFormation_IsActive__FPC4Moby(params->formation)) {
        if (params->formation->timer <= 2.0f) {
            SHOW_HELP(D_L08_00223868, -0x8E, 1);
        }
    }
    pos = &g_cvPMoby->pos;
    if (self->phase == 0 && SnowboardHelpController_IsInBigAir__FPC4VEC3(pos)) {
        HUDHELP_ForgetHelpWasShown__Fi(-0x191);
        SHOW_HELP(D_L08_00223880, -0x191, 0);
        self->phase = 1;
    }
    if (!HUDHELP_WasShown__Fi(-0xF7)) {
        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->caveTriggers[0], pos) || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->caveTriggers[1], pos)) {
            SHOW_HELP(D_L08_00223890, -0xF7, 0);
        }
    }
}
