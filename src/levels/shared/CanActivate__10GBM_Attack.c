/* CanActivate__10GBM_Attack -- 124 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The attack can start when the target is an electrode (by its type id) and
 * lies within reach on the ground plane.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Matrix {
    VEC4 row[4];
} Matrix;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct Moby {
    Matrix matrix;              /* 0x00 */
    MobyType *type;             /* 0x40 */
    char pad_44[0x14];
    struct GadgetBotState *state;   /* 0x58 */
} Moby;

typedef struct GadgetBotState {
    char pad_00[0x88];
    Moby *target;               /* 0x88 */
} GadgetBotState;

typedef struct AttackData {
    int phase;                  /* 0x00 */
    char pad_04[4];
    char group[0x14];           /* 0x08: particle group */
    Matrix matrix;              /* 0x1C */
    void *electricity[6];       /* 0x5C */
    char pad_74[0x48];
    VEC4 end;                   /* 0xBC */
} AttackData;

typedef struct StateMachine {
    char pad_00[0x0C];
    AttackData *data;           /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct GBM_Attack {
    void *unk_00;
    StateMachine *machine;      /* 0x04 */
} GBM_Attack;

int CanActivate__10GBM_Attack(GBM_Attack *self)
{
    Moby *moby = self->machine->moby;
    Moby *target = moby->state->target;

    if (target == 0 || target->type->id != 0xA75103E8) {
        return 0;
    }
    {
        float dx = target->matrix.row[3].x - moby->matrix.row[3].x;
        float dz = target->matrix.row[3].z - moby->matrix.row[3].z;

        return dx * dx + dz * dz <= 0.75f;
    }
}
