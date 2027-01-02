/* Update__9NinjaSparf -- 548 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates a sparring ninja: finds its partner, watches for the player, and fights the
 * partner blow by blow.
 */

typedef struct MobyDef {
    char pad0[0x3C];
    unsigned int flags;
} MobyDef;

typedef struct MobyType {
    char pad0[0x10];
    MobyDef *def;
} MobyType;

struct NinjaVars;

typedef struct Moby {
    char pad0[0x40];
    MobyType *type;
    char pad44[0x14];
    struct NinjaVars *vars;
} Moby;

typedef struct SparData {
    float timer;
    unsigned int substate;
    unsigned char hasStruck;
} SparData;

typedef struct StateContext {
    char pad0[0xC];
    SparData *data;
    Moby *moby;
} StateContext;

struct Alert_Data;
struct Alert_Config;

typedef struct AlertInfo {
    struct Alert_Data *data;
    const struct Alert_Config *config;
    Moby *moby;
} AlertInfo;

typedef struct NinjaSpar {
    void *vtable;
    StateContext *context;
    int pad8;
    AlertInfo *alert;
    int pad10;
    Moby *partnerMoby;
    int role;
    struct NinjaSpar *partner;
} NinjaSpar;

typedef struct NinjaVars {
    char pad0[0x7C];
    NinjaSpar spar;
} NinjaVars;

extern const float D_L04_002C9A80;
extern int rand(void);
extern int CheckPartnerHealth__9NinjaSpar(NinjaSpar *self);
extern void SetFollower__9NinjaSparP9NinjaSpar(NinjaSpar *self, NinjaSpar *follower);
extern void SwitchSubstate__9NinjaSpar17NinjaSparSubstate(NinjaSpar *self, int substate);
extern int Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(Moby *moby, Moby *eyes, const struct Alert_Config *config, struct Alert_Data *data, const Moby *matrix, unsigned int flags);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int blend);

static __inline__ NinjaVars *GetNinjaVars(const Moby *moby)
{
    return moby->type->def->flags & 0x4000 ? moby->vars : 0;
}

void Update__9NinjaSparf(NinjaSpar *self, float dt)
{
    Moby *moby;
    SparData *data;

    if (CheckPartnerHealth__9NinjaSpar(self))
        return;
    moby = self->context->moby;
    if (self->role == -1) {
        self->role = 0;
        self->partner = &GetNinjaVars(self->partnerMoby)->spar;
        SetFollower__9NinjaSparP9NinjaSpar(self->partner, self);
    }
    if (Alert_UpdateDetection__FP4MobyT0PC12Alert_ConfigP10Alert_DataPC7MATRIX4Ui(self->alert->moby, moby, self->alert->config, self->alert->data, self->context->moby, 2))
        return;
    data = self->context->data;
    switch (data->substate) {
    case 0:
        if (self->role != 0)
            return;
        data->timer -= 1.0f / 25.0f;
        if (data->timer <= 0.0f) {
            if (rand() & 1) {
                SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self, 1);
            } else {
                SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self->partner, 1);
                data->timer = D_L04_002C9A80;
            }
        }
        break;
    case 1:
        if (!data->hasStruck && MOBY_GetMobyAnimTime__FPC4Moby(moby) >= 0.2f) {
            data->hasStruck = 1;
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self->partner, 2);
        }
    case 2:
    case 5:
    case 6:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1))
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self, 0);
        break;
    case 3:
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self, 4);
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self->partner, 6);
        }
        break;
    case 4:
        data->timer -= 1.0f / 25.0f;
        if (data->timer <= 0.0f)
            SwitchSubstate__9NinjaSpar17NinjaSparSubstate(self, 5);
        break;
    }
}
