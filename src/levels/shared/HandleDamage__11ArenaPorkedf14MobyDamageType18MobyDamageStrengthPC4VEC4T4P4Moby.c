/* HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 528 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reacts to damage. The pig weapon replaces the enemy by a pig, or vaporizes it when
 * the damage is fatal; an enemy already porked is only hurt by a pig.
 */

typedef struct Moby Moby;
typedef struct ArenaPorked ArenaPorked;
typedef struct VEC4 VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id; /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyClass {
    char pad_00[0x3C];
    unsigned int flags; /* 0x3C */
} MobyClass;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms; /* 0x04 */
    char pad_08[8];
    MobyClass *info; /* 0x10 */
    char pad_14[0x1C];
    unsigned int id; /* 0x30 */
} MobyType;

struct Moby {
    char pad_00[0x40];
    MobyType *type;     /* 0x40 */
    unsigned char form; /* 0x44 */
    char pad_45[0x13];
    float *health; /* 0x58 */
};

typedef struct PorkedData {
    Moby *pig;          /* 0x00 */
    unsigned char done; /* 0x04 */
} PorkedData;

typedef struct ArenaStateMachine {
    int unk_00;
    ArenaPorked *current; /* 0x04 */
    int unk_08;
    PorkedData *data; /* 0x0C */
    Moby *moby;       /* 0x10 */
} ArenaStateMachine;

typedef struct PorkedVtable {
    char pad_00[0x60];
    short vaporizeDelta; /* 0x60 */
    short vaporizeIndex;
    void (*vaporize)(void *self); /* 0x64 */
} PorkedVtable;

struct ArenaPorked {
    int unk_00;
    ArenaStateMachine *machine; /* 0x04 */
    const PorkedVtable *vtable; /* 0x08 */
    int unk_0C;
    float cooldown; /* 0x10 */
};

extern int G_levelId;
extern void SetActiveState__12StateMachineP5State(ArenaStateMachine *machine, ArenaPorked *state);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHealth__FUiUib(unsigned int id, unsigned int level, int replay);
extern Moby *PiggyNormal_Spawn__FP4Moby10DamageInfoff(Moby *moby, int info, float health, float damage);

static __inline__ float *GetHealth(Moby *moby)
{
    return (moby->type->info->flags & 0x10000) ? moby->health : 0;
}

static __inline__ int TakeHealth(Moby *moby, float damage)
{
    float *health = GetHealth(moby);

    *health -= damage;
    return *health <= 0.0f;
}

static __inline__ void Vaporize(ArenaPorked *self)
{
    self->vtable->vaporize((char *)self + self->vtable->vaporizeDelta);
}

int HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ArenaPorked *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir, Moby *attacker)
{
    if (type == 9) {
        Moby *moby;
        PorkedData *data;
        unsigned int id;

        if (self->machine->current == self || self->cooldown != 0.0f)
            return 1;
        moby = self->machine->moby;
        if (TakeHealth(moby, damage)) {
            Vaporize(self);
            PiggyNormal_Spawn__FP4Moby10DamageInfoff(moby, 3, 0.0f, 0.0f);
            return 3;
        }
        SetActiveState__12StateMachineP5State(self->machine, self);
        data = self->machine->data;
        id = moby->type->forms[moby->form].id;
        data->pig = PiggyNormal_Spawn__FP4Moby10DamageInfoff(moby, 2, ENEMYSTATS_GetHealth__FUiUib(id, G_levelId, GLOBALVARS_IsInReplayMode__Fv()), damage);
        if (data->pig == 0)
            data->done = 1;
        return 2;
    }
    if (self->machine->current == self) {
        if (attacker != 0 && attacker->type->id == 0x3ECF473D) {
            if (TakeHealth(self->machine->moby, damage)) {
                Vaporize(self);
                return 3;
            }
            return 2;
        }
        return 0;
    }
    return -1;
}
