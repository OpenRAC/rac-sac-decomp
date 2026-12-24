/* Level08GraveyardHelpManager_Update__FP4Mobyf -- 248 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Shows each of the three help texts of the graveyard once, when the player
 * enters its trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;

typedef struct HelpManagerParams {
    Trigger *engineRoom;            /* 0x00 */
    Trigger *kudzu;                 /* 0x04 */
    Trigger *cargoShip;             /* 0x08 */
} HelpManagerParams;

typedef struct Moby {
    char pad_00[0x54];
    HelpManagerParams *params;      /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const char D_L22_002B6F68[];
extern const char D_L22_002B6F78[];
extern const char D_L22_002B6F88[];

extern int HUDHELP_WasShown__Fi(int id);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void HUDHELP_showHelp__FPCciUibT3(const char *text, int id, unsigned int flags, int a3, int a4);

#define SHOW_HELP_INSIDE(trigger, text, id) \
    do { \
        if (!HUDHELP_WasShown__Fi(id) && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(trigger, &g_pActivePlayer->pos)) \
            HUDHELP_showHelp__FPCciUibT3(text, id, 0xFFFFFFFF, 0, 0); \
    } while (0)

void Level08GraveyardHelpManager_Update__FP4Mobyf(Moby *self, float dt)
{
    HelpManagerParams *params = self->params;

    SHOW_HELP_INSIDE(params->engineRoom, D_L22_002B6F68, -0xAD);
    SHOW_HELP_INSIDE(params->kudzu, D_L22_002B6F78, -0x16B);
    if (HUDHELP_WasShown__Fi(-0x16C))
        return;
    if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->cargoShip, &g_pActivePlayer->pos))
        HUDHELP_showHelp__FPCciUibT3(D_L22_002B6F88, -0x16C, 0xFFFFFFFF, 0, 0);
}
