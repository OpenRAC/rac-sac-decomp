/* ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3 -- 208 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sends the guard to investigate a position. On request the player is told to hide: with
 * one help text the first time, with another one after that.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct GuardParams {
    char pad_00[0x34];
    struct Moby *controller;        /* 0x34 */
} GuardParams;

typedef struct Alert_Data {
    char pad_00[0x10];
    unsigned int level;             /* 0x10 */
} Alert_Data;

typedef struct GuardData {
    char pad_00[0x88];
    Alert_Data alert;               /* 0x88 */
    char pad_9C[5];
    unsigned char helpFlag;         /* 0xA1 */
    char pad_A2[0x4A];
    float investigateTime;          /* 0xEC */
} GuardData;

typedef struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    GuardParams *params;            /* 0x54 */
    GuardData *data;                /* 0x58 */
} Moby;

extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(struct Moby *controller, struct Moby *moby,
                                                                                     Alert_Data *alert, int level, const VEC3 *pos);
extern int HUDHELP_WasShown__Fi(int id);
extern int HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int time, int force, int queue);
extern void HUDHELP_ForgetHelpWasShown__Fi(int id);

#define SHOW_HELP(text, id, force) \
    do { \
        HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, force, 0); \
    } while (0)

void ExpatGuard_InvestigatePos__FP4MobyPC4VEC3UibT3(Moby *moby, const VEC3 *pos, unsigned int mode, int showHelp, int helpFlag)
{
    GuardParams *params = moby->params;
    GuardData *data = moby->data;

    moby->mode = mode;
    Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(params->controller, moby, &data->alert, 2, pos);
    data->investigateTime = 4.5f;
    if (showHelp) {
        if (!HUDHELP_WasShown__Fi(-0xD8)) {
            SHOW_HELP("ht_hide_Clank", -0xD8, 1);
        } else {
            HUDHELP_ForgetHelpWasShown__Fi(-0x1DB);
            SHOW_HELP("cl_rio_hide", -0x1DB, 0);
        }
        data->helpFlag = helpFlag;
    }
}
