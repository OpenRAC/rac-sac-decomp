/* HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 488 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Damage during the take-down. Its own kind of damage starts the state; once active, a blow
 * lowers the health and either lets the enemy recover, turned to the player and alerted, or
 * destroys it.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

struct Alert_Data;
struct EnemyTakeDown;

typedef struct AnimTranslator {
    char pad_00[0x74];
    unsigned char ended;        /* 0x74 */
} AnimTranslator;

/* The part all enemies have at the start of their state. */
typedef struct Behavior {
    float health;               /* 0x00 */
} Behavior;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags;         /* 0x3C */
} MobyClass;

typedef struct MobyType {
    char pad_00[0x10];
    const MobyClass *info;      /* 0x10 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;             /* 0x00 */
    const MobyType *type;       /* 0x40 */
    char pad_44[0x14];
    Behavior *state;            /* 0x58 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;             /* 0x00 */
} PLAYER;

typedef struct EnemyTakeDownConfig {
    unsigned int anim;          /* 0x00 */
    unsigned int endAnim;       /* 0x04 */
} EnemyTakeDownConfig;

typedef struct EnemyMachine {
    int unk_00;
    struct EnemyTakeDown *active;   /* 0x04 */
    int unk_08;
    AnimTranslator *translator; /* 0x0C */
    Moby *moby;                 /* 0x10 */
} EnemyMachine;

typedef struct TakeDownMethod {
    short offset;
    short pad_02;
    void (*call)(void *self);
} TakeDownMethod;

typedef struct TakeDownTable {
    char pad_00[0x78];
    TakeDownMethod destroyMoby; /* 0x78 */
} TakeDownTable;

typedef struct EnemyTakeDown {
    int unk_00;
    EnemyMachine *machine;      /* 0x04 */
    const TakeDownTable *table; /* 0x08 */
    const EnemyTakeDownConfig *config;  /* 0x0C */
    char pad_10[8];
    Moby *alertMoby;            /* 0x18 */
    struct Alert_Data *alert;   /* 0x1C */
} EnemyTakeDown;

extern PLAYER *g_pActivePlayer;
extern float sqrtf(float x);
extern void SetActiveState__12StateMachineP5State(EnemyMachine *machine, EnemyTakeDown *state);
extern void AnimTranslator_Stop__FP14AnimTranslator(AnimTranslator *translator);
extern void MOBY_SnapMobyAnim__FP4MobyUif(Moby *moby, unsigned int anim, float t);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(VEC4 *left, VEC4 *up, const VEC3 *at);
extern void Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(Moby *moby, Moby *source, struct Alert_Data *alert, int level, const VEC3 *pos);

static __inline__ Behavior *GetBehavior(Moby *moby)
{
    return (moby->type->info->flags & 0x4000) ? moby->state : 0;
}

static __inline__ int IsActive(const EnemyTakeDown *active, const EnemyTakeDown *state)
{
    return active == state;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

/* Horizontal direction from one place to another, or the given one when they coincide. */
static __inline__ void FlatDirection(VEC3 *out, const VEC4 *from, const VEC4 *to, const VEC4 *otherwise)
{
    float lengthSq;

    out->x = to->x - from->x;
    out->z = to->z - from->z;
    out->y = 0.0f;
    lengthSq = out->x * out->x + out->z * out->z;
    if (lengthSq < 9.53674316e-07f) {
        out->x = otherwise->x;
        out->z = otherwise->z;
    } else {
        float scale = 1.0f / Sqrt(lengthSq);

        float x = scale * out->x;

        out->z = scale * out->z;
        out->x = x;
    }
}

static __inline__ void SetAxis(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int HandleDamage__13EnemyTakeDownf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(EnemyTakeDown *self, float amount, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *source)
{
    EnemyMachine *machine = self->machine;
    EnemyTakeDown *active = machine->active;
    Moby *moby;
    AnimTranslator *translator;

    if (!IsActive(active, self)) {
        if (type == 14) {
            SetActiveState__12StateMachineP5State(machine, self);
            return 1;
        }
        return -1;
    }
    if (type != 14)
        return 1;
    moby = machine->moby;
    GetBehavior(moby)->health -= amount;
    translator = self->machine->translator;
    if (strength == 0) {
        VEC3 at;

        AnimTranslator_Stop__FP14AnimTranslator(translator);
        translator->ended = 1;
        MOBY_SnapMobyAnim__FP4MobyUif(moby, self->config->endAnim, 0.0f);
        FlatDirection(&at, &moby->matrix.row[3], &g_pActivePlayer->matrix.row[3], &moby->matrix.row[2]);
        VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&moby->matrix.row[0], &moby->matrix.row[1], &at);
        SetAxis(&moby->matrix.row[2], &at);
        Alert_SwitchThreatLevel__FP4MobyT0P10Alert_Data17Alert_ThreatLevelPC4VEC3(self->alertMoby, moby, self->alert, 3, 0);
        return 2;
    }
    active->table->destroyMoby.call((char *)active + active->table->destroyMoby.offset);
    return 3;
}
