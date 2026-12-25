/* FireProjectile__18BoltThief_BoltBombPC4VEC3P4VEC3 -- 112 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws a bomb along the thief's forward direction; the kind of bomb depends on
 * the type of the thief. The direction passed in is not used.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct MobyForm {
    char pad_00[0x20];
    unsigned int id;            /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 forward;               /* 0x20 */
    char pad_2C[0x14];
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
} Moby;

typedef struct BombParams {
    char pad_00[0x8];
    float unk_08;
    float unk_0C;
} BombParams;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                 /* 0x0C */
    Moby *moby;                 /* 0x10 */
} StateMachine;

typedef struct BoltThief_BoltBomb {
    int unk_00;
    StateMachine *machine;      /* 0x04 */
    char pad_08[0x8];
    BombParams *params;         /* 0x10 */
} BoltThief_BoltBomb;

extern int BoltThiefBomb_Spawn__FP4MobyPC4VEC3T1ffUi(Moby *moby, const VEC3 *pos, const VEC3 *dir, float a, float b,
                                                     unsigned int type);

void FireProjectile__18BoltThief_BoltBombPC4VEC3P4VEC3(BoltThief_BoltBomb *self, const VEC3 *pos, VEC3 *dir)
{
    Moby *moby = self->machine->moby;

    BoltThiefBomb_Spawn__FP4MobyPC4VEC3T1ffUi(moby, pos, &moby->forward, self->params->unk_0C, self->params->unk_08,
                                              moby->type->forms[moby->form].id == 0x0CAD4AF1 ? 0xE75263F8
                                                                                            : 0x0D0D765D);
}
