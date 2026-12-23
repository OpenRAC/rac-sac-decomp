/* Drone_Term__FP4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Ends a drone: unlinks it, gives back its attack slot in the enemy
 * controller, destroys its remaining status effects and shows and plays the
 * explosion.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct VMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    int (*func)();                  /* 0x04 */
} VMethod;

typedef struct Effect {
    struct Effect *next;            /* 0x00 */
    struct Effect *prev;            /* 0x04 */
    const VMethod *vtbl;            /* 0x08 */
} Effect;

typedef struct EffectList {
    Effect *head;                   /* 0x00 */
} EffectList;

typedef struct GridLink {
    struct GridLink *next;          /* 0x00 */
    char pad_04[0x10];
    struct GridLink **prev;         /* 0x14 */
} GridLink;

/* One attack slot of the enemy controller. */
typedef struct AttackSlot {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} AttackSlot;

typedef struct ControllerData {
    AttackSlot slots[12];           /* 0x000 */
    char pad_180[0x14];
    unsigned char numActive;        /* 0x194 */
} ControllerData;

typedef struct ControllerMoby {
    char pad_00[0x58];
    ControllerData *data;           /* 0x58 */
} ControllerMoby;

typedef struct DroneParams {
    char pad_00[0x38];
    ControllerMoby *controller;     /* 0x38 */
} DroneParams;

typedef struct DroneContent {
    char pad_00[8];
    GridLink link;                  /* 0x008 */
    char pad_20[0x34];
    unsigned int slot;              /* 0x054 */
    char pad_58[0x234];
    unsigned int sound;             /* 0x28C */
    EffectList effects;             /* 0x290 */
} DroneContent;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    DroneParams *params;           /* 0x54 */
    DroneContent *state;           /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

extern const SOUND_ASSET_HANDLE D_L16_003B96D0[];

extern void *memset(void *dst, int value, unsigned int size);
extern void EnemyController_StopRanged__FP4MobyUi(ControllerMoby *controller, unsigned int slot);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);
extern void LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(Moby *moby);
extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby,
    const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int flag, float distance,
    unsigned char arg6, int arg7);

#define POS(m) ((VEC3 *)&(m)->matrix.row[3])

static __inline__ int TestBit(int flags, int bit)
{
    return (flags >> bit) & 1;
}

static __inline__ int IsAttacking(ControllerMoby *controller, unsigned int slot)
{
    return TestBit(controller->data->slots[slot].flags, 5);
}

/* Frees an attack slot; 0xFF stands for no slot. */
static __inline__ void ReleaseSlot(ControllerMoby *controller, unsigned int slot)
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

/* The method that removes an effect from the enemy returns nothing. */
typedef void (*EffectRemoveMethod)();

static __inline__ void DestroyEffects(EffectList *list, Moby *moby)
{
    while (list->head != 0) {
        Effect *effect = list->head;

        effect->vtbl[4].func((char *)effect + effect->vtbl[4].delta, moby);
        ((EffectRemoveMethod)effect->vtbl[2].func)((char *)effect + effect->vtbl[2].delta, moby);
    }
}

void Drone_Term__FP4Moby(Moby *self)
{
    DroneContent *content = self->state;
    DroneParams *params = self->params;

    UnlinkNode(&content->link);
    if (content->slot != 0xFF) {
        if (IsAttacking(params->controller, content->slot)) {
            EnemyController_StopRanged__FP4MobyUi(params->controller, content->slot);
        }
        ReleaseSlot(params->controller, content->slot);
    }
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, POS(self));
    DestroyEffects(&content->effects, self);
    if (self->flags & 8)
        LEVEL_DontRespawnMobyAfterCheckpoint__FP4Moby(self);
    MOBY_StopSound__FUi(content->sound);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, D_L16_003B96D0, 1.0f, 1.0f, 1,
        1.0f, 0, 0);
}
