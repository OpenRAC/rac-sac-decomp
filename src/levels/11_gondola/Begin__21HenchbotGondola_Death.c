/* Begin__21HenchbotGondola_Death -- 160 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the death state: gives back the attack slot of the enemy and sets one flag
 * of its moby.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    u16 flags;                              /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];                   /* 0x000 */
    char pad_180[0x14];
    u8 numActive;                           /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;                   /* 0x58 */
} ControllerMoby;

typedef struct EnemyData {
    char pad_00[0x24];
    ControllerMoby *controller;             /* 0x24 */
    char pad_28[0x68];
    u32 slot;                               /* 0x90 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct HenchbotGondola_Death {
    int field_00;
    StateMachine *machine;                  /* 0x04 */
} HenchbotGondola_Death;

extern void *memset(void *dst, int value, u32 size);

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    ControllerData *data = controller->data;
    AttackSlot *entry = &data->slots[slot];

    if (entry->flags & 1) {
        data->numActive--;
    }
    memset(entry, 0, sizeof(AttackSlot));
}

void Begin__21HenchbotGondola_Death(HenchbotGondola_Death *self)
{
    Moby *moby = self->machine->moby;
    EnemyData *data = moby->data;

    if (data->slot != 0xFF) {
        ReleaseSlot(data->controller, data->slot);
        data->slot = 0xFF;
        moby->flags &= ~0x10;
        moby->flags |= 8;
    }
    moby->flags |= 8;
}
