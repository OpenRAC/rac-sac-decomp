/* CanActivate__24Tyranoid_SuperRollAttack -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The attack can start when the tyranoid has a slot whose second flag is set,
 * is on screen, and the rush attack itself can start.
 */

struct Slot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
};

struct Table {
    char pad_00[0x58];
    struct Slot *slots;             /* 0x58 */
};

struct TyranoidData {
    char pad_00[0x20];
    const struct Table *table;      /* 0x20 */
    char pad_24[0x1C];
    unsigned int index;             /* 0x40 */
};

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    const struct TyranoidData *data; /* 0x58 */
};

struct StateMachine {
    char pad_00[0x10];
    const struct Moby *actor;       /* 0x10 */
};

struct Tyranoid_SuperRollAttack {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
};

extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern int CanActivate__15ArenaRushAttack(struct Tyranoid_SuperRollAttack *self);

static __inline__ int HasFlag(const struct TyranoidData *data, int bit)
{
    const struct Slot *slot = &data->table->slots[data->index];

    return (slot->flags >> bit) & 1;
}

/* A truth value as the C++ helper returns it. */
typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ Bool CanStart(int onScreen, const struct TyranoidData *data, int ready)
{
    Bool result;

    result.value = onScreen && HasFlag(data, 1) && ready;
    return result;
}

int CanActivate__24Tyranoid_SuperRollAttack(struct Tyranoid_SuperRollAttack *self)
{
    const struct Moby *moby = self->machine->actor;
    const struct TyranoidData *data = moby->data;
    int onScreen;
    int ready;

    if (data->table == 0 || data->index == 0xFF)
        return 0;
    onScreen = GU_IsOnScreen__FPC4VEC3(&moby->pos);
    ready = CanActivate__15ArenaRushAttack(self);
    return CanStart(onScreen, data, ready).value;
}
