/* TrooperChamberLockLogic_Update__FP4Mobyf -- 224 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Locks both doors of the trooper chamber or opens the one the player stands at,
 * depending on the state of the chamber.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct DoorParams {
    char pad_00[0xE];
    unsigned char locked;           /* 0x0E */
} DoorParams;

typedef struct ChamberLockParams {
    Moby *firstDoor;                /* 0x00 */
    const void *firstTrigger;       /* 0x04 */
    Moby *secondDoor;               /* 0x08 */
    const void *secondTrigger;      /* 0x0C */
    Moby *trooper;                  /* 0x10 */
    const void *chamberTrigger;     /* 0x14 */
} ChamberLockParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);

static __inline__ void SetLocked(Moby *door, int locked)
{
    ((DoorParams *)door->params)->locked = locked;
}

void TrooperChamberLockLogic_Update__FP4Mobyf(Moby *self, float dt)
{
    ChamberLockParams *params = self->params;

    if ((params->trooper->flags & 1) == 0) {
        if (!TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->chamberTrigger, &g_pActivePlayer->pos)) {
            if (params->firstDoor->mode == 0) {
                SetLocked(params->firstDoor, 1);
                SetLocked(params->secondDoor, 1);
            }
        }
    } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->firstTrigger, &g_pActivePlayer->pos)) {
        SetLocked(params->firstDoor, 0);
        SetLocked(params->secondDoor, 1);
    } else if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->secondTrigger, &g_pActivePlayer->pos)) {
        SetLocked(params->secondDoor, 0);
        SetLocked(params->firstDoor, 1);
    }
}
