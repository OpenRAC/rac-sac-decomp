/* CanActivate__20BoltThief_GetMadLoot -- 132 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The bolt thief goes for loot when it is not in mode 1, nothing occupies it
 * and bolts lie within ten units.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[8];
    unsigned int id;                /* 0x20 */
    char pad_24[0x10];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct BoltThiefState {
    char pad_00[0x54];
    int field_54;                   /* 0x54 */
} BoltThiefState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    BoltThiefState *state;          /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    void *data;                     /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct LootState {
    char pad_00[4];
    StateMachine *machine;          /* 0x04 */
} LootState;

extern int BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(const VEC3 *center, float radiusSquared);

static __inline__ int HasId(const Moby *moby, unsigned int id)
{
    return moby->type->forms[moby->form].id == id;
}

typedef struct Bool {
    unsigned char value;
} Bool;

static __inline__ Bool IsLootNear(const VEC3 *center, float radiusSquared)
{
    Bool near;

    near.value = BOLTACTOR_AreBoltsInSphere__FPC4VEC3f(center, radiusSquared) != 0;
    return near;
}

int CanActivate__20BoltThief_GetMadLoot(const LootState *self)
{
    const Moby *moby = self->machine->moby;
    Bool result;

    result.value = 0;
    if (HasId(moby, 0xCAD4AF1) && moby->mode != 1 && moby->state->field_54 == 0)
        result = IsLootNear(&moby->pos, 100.0f);
    return result.value;
}
