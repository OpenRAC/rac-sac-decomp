/* Update__26HenchbotHighStakes_RunCardf -- 356 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the henchman that runs a card to the table: he follows the path, is shocked by
 * the clank he meets, passes the card on, and hits the player at the end of the path.
 */

typedef struct Moby Moby;
typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct RunCardVars {
    char pad0[0x50];
    unsigned char done;
    char pad51[7];
    Moby *card;
    unsigned int damage;
    int pad60;
    unsigned int sound;
} RunCardVars;

typedef struct RunCardParams {
    char pad0[0x4C];
    Moby *clank;
    Moby *table;
} RunCardParams;

struct Moby {
    char pad0[0x30];
    VEC3 position;
    char pad3C[0xA];
    unsigned char substate;
    char pad47[0xD];
    RunCardParams *params;
    RunCardVars *vars;
    char pad5C[0x14];
    float timer;
};

typedef struct StateContext {
    char pad0[0x10];
    Moby *moby;
} StateContext;

typedef struct AiState {
    void *vtable;
    StateContext *context;
} AiState;

struct PLAYER;
typedef struct MobyShockedConfig { int words[1]; } MobyShockedConfig;
extern MobyShockedConfig D_L15_00298328[];
extern void Update__18HenchbotFollowPathf(AiState *self, float dt);
extern void HitEnd__18HenchbotFollowPath(AiState *self);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const MobyShockedConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, Moby *source, int sound);
extern void HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(Moby *card, int type, Moby *table);
extern void HighStakesGB_FocusCam__FP4VEC3(VEC3 *position);
extern void HighStakesGBClank_Damage__FP4MobyUif(Moby *clank, unsigned int damage, float strength);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int a, int b, int c);
extern void MOBY_StopSound__FUi(unsigned int sound);

void Update__26HenchbotHighStakes_RunCardf(AiState *self, float dt)
{
    Moby *moby = self->context->moby;
    RunCardVars *vars = moby->vars;
    RunCardParams *params = moby->params;

    switch (moby->substate) {
    case 0:
        Update__18HenchbotFollowPathf(self, dt);
        break;
    case 1:
        moby->substate = 2;
        break;
    case 2:
        moby->substate = 3;
        moby->timer = 100.0f;
        MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(moby, D_L15_00298328, 0.0f, 0, 0, 1, 0, 1);
        HighStakesCard_Pass__FP4Moby19HighStakesCardTypesT0(vars->card, 0, params->table);
        HighStakesGB_FocusCam__FP4VEC3(&moby->position);
        break;
    case 3:
        moby->timer -= 1.0f;
        if (moby->timer < 0.0f) {
            moby->substate = 4;
            MOBY_DestroyMoby__FP4MobybN21(vars->card, 1, 1, 1);
        }
        break;
    case 4:
        HitEnd__18HenchbotFollowPath(self);
        vars->done = 1;
        HighStakesGBClank_Damage__FP4MobyUif(params->clank, vars->damage, 12.0f);
        MOBY_StopSound__FUi(vars->sound);
        vars->card = 0;
        HighStakesGB_FocusCam__FP4VEC3(&params->clank->position);
        break;
    }
}
