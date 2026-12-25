/* CanActivate__19Tyranoid_RollAttack -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The attack can start when the tyranoid has a slot whose second flag is set,
 * is on screen, its cooldown is over and the target is far enough away. The
 * y and w components of the copied target position are stored but never read.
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

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

struct StateMachine {
    char pad_00[0x10];
    const struct Moby *actor;       /* 0x10 */
};

struct RollConfig {
    float minDistance;              /* 0x00 */
};

struct Tyranoid_RollAttack {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
    char pad_08[0xC];
    const struct RollConfig *config; /* 0x14 */
    char pad_18[4];
    float cooldown;                 /* 0x1C */
};

extern int GU_IsOnScreen__FPC4VEC3(const VEC3 *pos);
extern const VEC3 *ENEMYTARGET_GetTargetPos__FUi(unsigned int index);

static __inline__ void SetPoint(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = 1.0f;
}

/* A truth value as the C++ helper returns it. */
typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ int IsTargetFar(const struct Tyranoid_RollAttack *self)
{
    const struct Moby *moby = self->machine->actor;
    VEC4 target;
    float dx;
    float dz;

    SetPoint(&target, ENEMYTARGET_GetTargetPos__FUi(0));
    dx = moby->pos.x - target.x;
    dz = moby->pos.z - target.z;
    return dx * dx + dz * dz >= self->config->minDistance * self->config->minDistance;
}

static __inline__ int IsReady(const struct Tyranoid_RollAttack *self)
{
    int ready = 0;

    if (self->cooldown <= 0.0f)
        ready = IsTargetFar(self);
    return ready;
}

static __inline__ int HasFlag(const struct TyranoidData *data, int bit)
{
    const struct Slot *slot = &data->table->slots[data->index];

    return (slot->flags >> bit) & 1;
}

static __inline__ Bool CanStart(int onScreen, const struct TyranoidData *data, int ready)
{
    Bool result;

    result.value = onScreen && HasFlag(data, 1) && ready;
    return result;
}

int CanActivate__19Tyranoid_RollAttack(struct Tyranoid_RollAttack *self)
{
    const struct Moby *moby = self->machine->actor;
    const struct TyranoidData *data = moby->data;
    int onScreen;
    int ready;

    if (data->table == 0 || data->index == 0xFF)
        return 0;
    onScreen = GU_IsOnScreen__FPC4VEC3(&moby->pos);
    ready = IsReady(self);
    return CanStart(onScreen, data, ready).value;
}
