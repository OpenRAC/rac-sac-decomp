/* OnRespawn__14Lvl01TankDeathP4Moby -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Registers the respawned tank with its enemy controller again and restores its
 * full health.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct AnimState {
    char pad_00[0x10];
    float rate;                     /* 0x10 */
} AnimState;

typedef struct Moby {
    char matrix[0x30];              /* 0x00 */
    VEC3 pos;                       /* 0x30 */
    float w;                        /* 0x3C */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47;
    AnimState *anim;                /* 0x48 */
    char pad_4C[8];
    struct TankParams *params;      /* 0x54 */
    struct TankState *state;        /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct Lvl01TankDeath Lvl01TankDeath;

struct TankParams {
    char navigate[0x38];            /* 0x00 */
    Moby *controller;               /* 0x38 */
};

struct TankState {
    float health;                   /* 0x000 */
    char pad_004[0x2DF];
    unsigned char controllerSlot;   /* 0x2E3 */
};

extern unsigned int G_levelId;

extern int EnemyController_Add__FP4MobyT0P8Navigateff(Moby *controller, Moby *enemy, void *navigate, float radius, float height);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);

void OnRespawn__14Lvl01TankDeathP4Moby(Lvl01TankDeath *self, Moby *moby)
{
    struct TankState *state = moby->state;
    struct TankParams *params = moby->params;

    state->controllerSlot = EnemyController_Add__FP4MobyT0P8Navigateff(params->controller, moby, params->navigate, 0.5f, 1.0f);
    state->health = ENEMYSTATS_GetHealth__FUiUib(0xECB512FB, G_levelId, GLOBALVARS_IsInReplayMode__Fv());
}
