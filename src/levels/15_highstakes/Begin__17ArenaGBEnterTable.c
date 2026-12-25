/* Begin__17ArenaGBEnterTable -- 196 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets two flags of the assigned place at the table and one of the enemy, and clears
 * the data of the state; without a table the enemy is destroyed.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct TableSlot {
    char pad_00[0x1A];
    unsigned short flags; /* 0x1A */
    char pad_1C[0x4];
} TableSlot;

typedef struct Moby {
    char pad_00[0x58];
    TableSlot *slots; /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags; /* 0x64 */
} Moby;

typedef struct EnterData {
    int field_00; /* 0x00 */
    int field_04; /* 0x04 */
    VEC3 velocity; /* 0x08 */
    unsigned char field_14; /* 0x14 */
} EnterData;

typedef struct BehaviorOwner {
    char pad_00[0xC];
    struct EnterData *data; /* 0x0C */
    Moby *moby; /* 0x10 */
} BehaviorOwner;

typedef struct ArenaGBEnterTable {
    char pad_00[0x4];
    BehaviorOwner *owner; /* 0x04 */
    char pad_08[0xC];
    Moby *controller; /* 0x14 */
    unsigned int slot; /* 0x18 */
} ArenaGBEnterTable;

extern const VEC3 g_zeroVec3;

extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void Copy3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ TableSlot *GetSlot(Moby *table, unsigned int slot)
{
    return &table->slots[slot];
}

void Begin__17ArenaGBEnterTable(ArenaGBEnterTable *self)
{
    EnterData *data = self->owner->data;

    if (self->controller == 0) {
        MOBY_DestroyMoby__FP4MobybN21(self->owner->moby, 1, 1, 1);
        return;
    }
    GetSlot(self->controller, self->slot)->flags |= 0x10;
    GetSlot(self->controller, self->slot)->flags |= 4;
    self->owner->moby->flags |= 0x400;
    data->field_00 = 0;
    data->field_14 = 0;
    data->field_04 = 0;
    Copy3(&data->velocity, &g_zeroVec3);
}
