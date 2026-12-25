/* Begin__24Tyranoid_SuperRollAttack -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the attack's time and dust count, sets flag 0x10 of the tyranoid's
 * slot, plays a sound and starts the rush attack. The result of the sound call
 * is not used.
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

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

struct Moby {
    char pad_00[0x58];
    const struct TyranoidData *data; /* 0x58 */
};

struct RollData {
    char pad_00[0x28];
    float time;                     /* 0x28 */
    float dustCount;                /* 0x2C */
};

struct StateMachine {
    char pad_00[0xC];
    struct RollData *transient;     /* 0x0C */
    struct Moby *actor;             /* 0x10 */
};

struct Tyranoid_SuperRollAttack {
    char pad_00[4];
    const struct StateMachine *machine; /* 0x04 */
};

extern SOUND_ASSET_HANDLE D_L03_003D8718;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(
    struct Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int loop,
    float range, unsigned char channel, int flag);
extern void Begin__15ArenaRushAttack(struct Tyranoid_SuperRollAttack *self);

void Begin__24Tyranoid_SuperRollAttack(struct Tyranoid_SuperRollAttack *self)
{
    struct RollData *roll = self->machine->transient;
    struct Moby *moby;
    const struct TyranoidData *data;
    struct Slot *slot;

    roll->time = 0.0f;
    roll->dustCount = 0.0f;
    moby = self->machine->actor;
    data = moby->data;
    slot = &data->table->slots[data->index];
    slot->flags |= 0x10;
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L03_003D8718, 1.0f, 1.0f, 1,
                                                          1.0f, 0, 0);
    Begin__15ArenaRushAttack(self);
}
