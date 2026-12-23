/* ArenaAmoeboidSmall_Explode__FP4Moby -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Bursts a small amoeboid: gives back its attack slot in the enemy controller, takes
 * it out of the world grid, splashes goo and destroys it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/ArenaTyranoid_Term__FP4Moby.c.
 */

typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct GridLink {
    struct GridLink *next;                  /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;                 /* 0x14 */
} GridLink;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    u16 flags;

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
    char pad_00[8];
    GridLink link;                          /* 0x08 */
    ControllerMoby *controller;             /* 0x20 */
    char pad_24[0x1C];
    u32 slot;                               /* 0x40 */
    char pad_44[3];
    u8 solid;                               /* 0x47 */
} EnemyData;

typedef struct EnemyMoby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} EnemyMoby;

extern char D_L03_002D46C0[];
extern void GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(void *matrix, const void *config);
extern void MOBY_DestroyMoby__FP4MobybN21(EnemyMoby *moby, int flag1, int flag2, int flag3);
extern void *memset(void *dst, int value, u32 size);
extern void EnemyController_StopChase__FP4MobyUi(ControllerMoby *controller, u32 slot);

static __inline__ int IsAttacking(ControllerMoby *controller, u32 slot)
{
    return controller->data->slots[slot].flags & 1;
}

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, u32 slot)
{
    if (slot != 0xFF) {
        ControllerData *data = controller->data;
        AttackSlot *entry = &data->slots[slot];

        if (entry->flags & 1) {
            data->numActive--;
        }
        memset(entry, 0, sizeof(AttackSlot));
    }
}

static __inline__ void UnlinkNode(GridLink *link)
{
    if (link->prev != 0) {
        *link->prev = link->next;
        if (link->next != 0) {
            link->next->prev = link->prev;
        }
        link->prev = 0;
    }
}

void ArenaAmoeboidSmall_Explode__FP4Moby(EnemyMoby *moby)
{
    EnemyData *data = moby->data;

    if (data->controller != 0 && data->slot != 0xFF) {
        if (IsAttacking(data->controller, data->slot)) {
            EnemyController_StopChase__FP4MobyUi(data->controller, data->slot);
        }
        ReleaseSlot(data->controller, data->slot);
        data->controller = 0;
    }
    if (data->solid != 0) {
        UnlinkNode(&data->link);
        data->solid = 0;
    }
    moby->flags |= 8;
    GooSplash_Spawn__FP7MATRIX4PC15GooSplashConfig(moby, D_L03_002D46C0);
    MOBY_DestroyMoby__FP4MobybN21(moby, 1, 1, 1);
}
