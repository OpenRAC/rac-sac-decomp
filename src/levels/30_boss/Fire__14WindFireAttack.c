/* Fire__14WindFireAttack -- 184 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a flame wall two units in front of the boss, along the direction its
 * upper body faces, and records it in the next slot. The index is only reset
 * above 10, so it also reaches 10, one past the ten slots that Begin clears. That
 * eleventh slot lies on field_60 and nextSlot, which the retail code overwrites
 * in that case; the union shows the overlap.
 */

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct BossState {
    char pad_00[0x5C];
    VEC2 upperDir;                  /* 0x5C */
} BossState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x1C];
    BossState *state;               /* 0x58 */
} Moby;

typedef struct FlameSlot {
    Moby *wall;                     /* 0x00 */
    float time;                     /* 0x04 */
} FlameSlot;

typedef struct WindFireData {
    int frame;                      /* 0x000 */
    int time;                       /* 0x004 */
    const VEC3 *center;             /* 0x008 */
    unsigned char firing;           /* 0x00C */
    union {
        FlameSlot slots[11];        /* 0x010 */
        struct {
            FlameSlot cleared[10];  /* 0x010 */
            int field_60;           /* 0x060 */
            int nextSlot;           /* 0x064 */
        } after;
    } flames;
    VEC2 turn;                      /* 0x068 */
    char vortex[0x2F4];             /* 0x070 */
    int field_364;                  /* 0x364 */
} WindFireData;

typedef struct StateContext {
    char pad_00[0xC];
    WindFireData *data;             /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateContext;

typedef struct WindFireAttack {
    char pad_00[4];
    StateContext *context;          /* 0x04 */
} WindFireAttack;

extern Moby *FlameWall_Create__FPC4VEC3T0b(const VEC3 *pos, const VEC3 *dir, int flag);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Fire__14WindFireAttack(WindFireAttack *self)
{
    Moby *moby = self->context->moby;
    WindFireData *data = self->context->data;
    BossState *state = moby->state;
    VEC3 dir;
    VEC3 pos;

    dir.x = state->upperDir.x;
    dir.z = state->upperDir.y;
    dir.y = 0.0f;
    Copy(&pos, &moby->pos);
    pos.x += dir.x * 2.0f;
    pos.z += dir.z * 2.0f;
    data->flames.slots[data->flames.after.nextSlot].wall = FlameWall_Create__FPC4VEC3T0b(&pos, &dir, 1);
    data->flames.slots[data->flames.after.nextSlot].time = 0.0f;
    data->flames.after.nextSlot++;
    if (data->flames.after.nextSlot > 10) {
        data->flames.after.nextSlot = 0;
    }
}
