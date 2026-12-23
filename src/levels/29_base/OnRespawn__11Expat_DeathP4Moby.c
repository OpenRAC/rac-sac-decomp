/* OnRespawn__11Expat_DeathP4Moby -- 164 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the respawned enemy with its controller, restores its health and
 * picks a shirt for it unless its form has a fixed one.
 */

typedef struct Moby Moby;

typedef struct Navigate {
    char pad_00[0x34];
    Moby *controller;               /* 0x34 */
} Navigate;

typedef struct ExpatData {
    float health;                   /* 0x00 */
    char pad_04[0xC0];
    unsigned char controllerSlot;   /* 0xC4 */
} ExpatData;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int nameHash;          /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    unsigned char shirt;            /* 0x47 */
    char pad_48[0xC];
    Navigate *navigate;             /* 0x54 */
    ExpatData *data;                /* 0x58 */
};

extern int G_levelId;
extern float G_ExpatShared_ControllerRadius;
extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, Navigate *navigate, float radius,
                                                      float height);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int enemy, unsigned int level, int replay);
extern void ExpatShared_CalcShirtType__FUiPUc(unsigned int count, unsigned char *shirt);

void OnRespawn__11Expat_DeathP4Moby(void *self, Moby *moby)
{
    Navigate *navigate = moby->navigate;
    ExpatData *data = moby->data;
    float radius = G_ExpatShared_ControllerRadius;

    data->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(navigate->controller, moby, navigate,
                                                                         radius, radius);
    data->health = ENEMYSTATS_GetHealth__FUiUib(0xB150C270, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
    if (moby->type->forms[moby->form].nameHash != 0x59E3B0B2)
        ExpatShared_CalcShirtType__FUiPUc(4, &moby->shirt);
}
