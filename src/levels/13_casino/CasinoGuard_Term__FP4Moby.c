/* CasinoGuard_Term__FP4Moby -- 440 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Removes a casino guard: leaves the world grid, gives its record back to the guard
 * controller, destroys the attached items, stops the state machine and blows the
 * guard up with a burst of sparks and a sound.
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

typedef struct MobyForm {
    char pad_00[0xC];
    int solidMesh;                  /* 0x0C */
    int blocksPlayer;               /* 0x10 */
    int blocksCamera;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
    char pad_08[0x43];
    unsigned char category;         /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
} Moby;

/* A moving object's entry in the world grid, chained into a cell list. */
typedef struct WorldGridTransientLink {
    struct WorldGridTransientLink *next;    /* 0x00 */
    char pad_04[0xA];
    unsigned char kind;             /* 0x0E */
    unsigned char grid;             /* 0x0F */
    const Moby *owner;              /* 0x10 */
    struct WorldGridTransientLink *previous;    /* 0x14 */
} WorldGridTransientLink;

typedef struct StateMachine {
    char pad_00[0xF4];
} StateMachine;

typedef struct State {
    char pad_00[0x38];
} State;

/* One guard's record in the controller that commands it. */
typedef struct GuardRecord {
    char pad_00[0x1A];
    unsigned short flags;           /* 0x1A */
    char pad_1C[4];
} GuardRecord;

typedef struct GuardController {
    GuardRecord guards[12];         /* 0x000 */
    char pad_180[0x14];
    unsigned char activeCount;      /* 0x194 */
} GuardController;

typedef struct CasinoGuardParams {
    char pad_00[0x38];
    Moby *controller;               /* 0x38 */
    char pad_3C[0xC];
    Moby *spawnPoint;               /* 0x48 */
} CasinoGuardParams;

typedef struct AttachedItem AttachedItem;

typedef struct AttachedItemMethod {
    short delta;                    /* 0x00 */
    short index;                    /* 0x02 */
    void *function;                 /* 0x04 */
} AttachedItemMethod;

struct AttachedItem {
    char pad_00[8];
    AttachedItemMethod *methods;    /* 0x08 */
};

typedef struct AttachedItemList {
    AttachedItem *head;             /* 0x00 */
} AttachedItemList;

typedef struct CasinoGuardState {
    float health;                   /* 0x000 */
    char pad_04[4];
    WorldGridTransientLink link;    /* 0x008 */
    char pad_20[0x34];
    unsigned char record;           /* 0x054 */
    char pad_55[0x8F];
    StateMachine machine;           /* 0x0E4 */
    State idle;                     /* 0x1D8 */
    AttachedItemList items;         /* 0x210 */
} CasinoGuardState;

typedef struct SoundHandle {
    int id;                         /* 0x00 */
} SoundHandle;

extern SoundHandle D_L13_0039DBE8;
extern void *memset(void *dst, int value, unsigned int size);
extern void Terminate__12StateMachine(StateMachine *machine);
extern void ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int id);
extern void FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *position);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SoundHandle *sound, float volume, float pitch, int follow, float distance, unsigned char channel, int flag);

static __inline__ void UnlinkTransient(WorldGridTransientLink *link)
{
    if (link->previous != 0) {
        link->previous->next = link->next;
        if (link->next != 0)
            link->next->previous = link->previous;
        link->previous = 0;
    }
}

/* Gives a guard's record back to its controller; 0xFF stands for no record. */
static __inline__ void ReleaseGuard(const Moby *moby, unsigned char index)
{
    if (index != 0xFF) {
        GuardController *controller = moby->state;
        GuardRecord *record = &controller->guards[index];

        if (record->flags & 1)
            controller->activeCount--;
        memset(record, 0, sizeof(GuardRecord));
    }
}

typedef int (*NotifyMethod)(void *item, Moby *moby);
typedef void (*DestroyMethod)(void *item, Moby *moby);

static __inline__ void NotifyItem(AttachedItem *item, Moby *moby)
{
    ((NotifyMethod)item->methods[4].function)((char *)item + item->methods[4].delta, moby);
}

static __inline__ void DestroyItem(AttachedItem *item, Moby *moby)
{
    ((DestroyMethod)item->methods[2].function)((char *)item + item->methods[2].delta, moby);
}

static __inline__ void DestroyItems(AttachedItemList *list, Moby *moby)
{
    while (list->head != 0) {
        AttachedItem *item = list->head;

        NotifyItem(item, moby);
        DestroyItem(item, moby);
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC4 *base, const VEC4 *direction, float scale)
{
    out->x = base->x + direction->x * scale;
    out->y = base->y + direction->y * scale;
    out->z = base->z + direction->z * scale;
}

void CasinoGuard_Term__FP4Moby(Moby *self)
{
    CasinoGuardState *state = self->state;
    CasinoGuardParams *params = self->params;
    VEC3 position;

    UnlinkTransient(&state->link);
    ReleaseGuard(params->controller, state->record);
    DestroyItems(&state->items, self);
    Terminate__12StateMachine(&state->machine);
    self->flags |= 0x20;
    ShrapnelMoby_SpawnAndExplode__FPC7MATRIX4Ui(&self->matrix, 0x0E154F91);
    AddScaled(&position, &self->matrix.row[3], &self->matrix.row[1], 0.5f);
    FIRECRACKER_Emit__F27FIRECRACKER_SortedBuiltinIDPC4VEC3(0x16, &position);
    MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(self, &D_L13_0039DBE8, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
