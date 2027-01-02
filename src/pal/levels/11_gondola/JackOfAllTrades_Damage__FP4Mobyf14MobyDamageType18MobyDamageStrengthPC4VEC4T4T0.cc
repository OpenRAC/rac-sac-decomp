/* JackOfAllTrades_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Damages Jack of all Trades: fails the skill point when a forbidden weapon hits him, lets him
 * answer a punch while he moves, takes the damage off his health and flashes him red. Without
 * health he dies, with the skill point when it is still open; at nine tenths he goes on to the
 * next phase of the fight.
 *
 * Whether the hit kills him is worked out right after the damage and never read: the compiler
 * removes the test and leaves only the border of its block, which holds the address of the copied
 * health back until the lower limit is stored.
 */

typedef unsigned int u32;

struct VEC4 {
    float x, y, z, w;
};

struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
};

struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
};

struct Moby;

struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
};

struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
};

struct SkillPointTempData {
    char pad_00[0xD];
    unsigned char field_0D;                 /* 0x0D */
};

struct State {
    char pad_00[0x4C];
};

struct StateMachine {
    int f00;                                /* 0x00 */
    void *current;                          /* 0x04 */
};

struct JackParams {
    char pad_00[0x60];
    float health;                           /* 0x60 */
};

struct JackData {
    float health;                           /* 0x000 */
    char pad_004[0x38];
    float hurtTime;                         /* 0x03C */
    char pad_040[0x10];
    int phase;                              /* 0x050 */
    char pad_054[0x54];
    State reposition;                       /* 0x0A8 */
    char death[0x18];                       /* 0x0F4 */
    StateMachine machine;                   /* 0x10C */
};

struct PLAYER {
    char pad_000[0x260];
    Moby *moby;                             /* 0x260 */
};

extern "C" {
extern SkillPointTempData g_skillPointTempData;
extern PLAYER *g_pActivePlayer;
void Punched__15JOAT_Reposition(void *self);
void JackOfAllTrades_HandleDamageVO__FP4Moby(Moby *attacker);
void HUD_oneLiner__FPCcUi(const char *text, unsigned int id);
void GLOBAL_SetFlagBit__FUiUcUc(unsigned int index, unsigned char value, unsigned char bit);
void SetActiveState__12StateMachineP5State(StateMachine *self, void *state);
}

static inline const float &Max(const float &a, const float &b)
{
    return a < b ? b : a;
}

/* The value, but never less than the limit. */
static inline float AtLeast(const float &value, const float &limit)
{
    float x = value;

    return Max(x, limit);
}

static inline void Subtract(float &value, float amount)
{
    value -= amount;
}

/* The skill point is neither lost nor won yet. */
static inline int IsOpen(const SkillPointTempData *data)
{
    return data->field_0D > 0 && data->field_0D < 0x40;
}

extern "C" int JackOfAllTrades_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *from, const VEC4 *to, Moby *attacker)
{
    JackData *data = (JackData *)self->state;
    StateMachine *machine;
    bool killed;

    if (attacker == 0)
        return 1;
    if (IsOpen(&g_skillPointTempData)) {
        if (attacker->type->id == 0xF3AEA8BD || attacker->type->id == 0x7CC3E9BD || attacker->type->id == 0xA05EB178)
            g_skillPointTempData.field_0D = 0x80;
    }
    machine = &data->machine;
    if (attacker == g_pActivePlayer->moby && machine->current == &data->reposition)
        Punched__15JOAT_Reposition(&data->reposition);
    JackOfAllTrades_HandleDamageVO__FP4Moby(attacker);
    Subtract(data->health, damage);
    killed = damage > 0.0f && data->health <= 0.0f;
    data->health = AtLeast(data->health, 0.0f);
    data->hurtTime = 0.0f;
    self->color = 0xFF0000FF;
    self->flags |= 0x40;
    if (machine->current != data->death && data->health <= 0.0f) {
        if (IsOpen(&g_skillPointTempData)) {
            HUD_oneLiner__FPCcUi(0, 0x765);
            GLOBAL_SetFlagBit__FUiUcUc(26, 0xFF, 7);
            g_skillPointTempData.field_0D = 0x40;
        }
        SetActiveState__12StateMachineP5State(machine, data->death);
        return 3;
    }
    if (data->phase == 0) {
        if (data->health / ((JackParams *)self->params)->health <= 0.9f)
            data->phase = 1;
    }
    return 2;
}
