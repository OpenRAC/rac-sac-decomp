/* HandleDamage__20MaceGladiator_Porkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ignores damage of type 9 on the giant gladiator and any damage while the
 * jump slam is the active state; the common state handles the rest.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int modelHash;         /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct State {
    char pad_00[0xC];
} State;

typedef struct ArenaMaceGladiatorContent {
    char pad_000[0x34];
    State *activeState;             /* 0x034 */
    char pad_038[0x16C];
    State jumpSlam;                 /* 0x1A4 */
} ArenaMaceGladiatorContent;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    char pad_45[0x13];
    ArenaMaceGladiatorContent *state;   /* 0x58 */
} Moby;

typedef struct ArenaStateMachine {
    char pad_00[0x10];
    Moby *moby;                     /* 0x10 */
} ArenaStateMachine;

typedef struct ArenaPorked {
    int unk_00;                     /* 0x00 */
    ArenaStateMachine *machine;     /* 0x04 */
} ArenaPorked;

extern int HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ArenaPorked *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *source);

int HandleDamage__20MaceGladiator_Porkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
    ArenaPorked *self, float damage, int type, int strength, const VEC4 *pos, const VEC4 *dir,
    Moby *source)
{
    Moby *moby = self->machine->moby;
    ArenaMaceGladiatorContent *content = moby->state;

    if (moby->type->forms[moby->form].modelHash == 0x51798081 && type == 9)
        return -1;
    if (content->activeState == &content->jumpSlam)
        return -1;
    return HandleDamage__11ArenaPorkedf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(
        self, damage, type, strength, pos, dir, source);
}
