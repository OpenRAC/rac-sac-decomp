/* Lvl07VaultDoor_CanPlayerOpenDoor__FP4Moby -- 140 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the player may open a vault door: he stands in its trigger, and
 * its lock is open, absent or bypassed from the inner trigger.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Trigger Trigger;
typedef struct Moby Moby;

typedef struct VaultDoorParams {
    Trigger *trigger;               /* 0x00 */
    char pad_04[4];
    Moby *lock;                     /* 0x08 */
    Trigger *innerTrigger;          /* 0x0C */
} VaultDoorParams;

struct Moby {
    char pad_00[0x45];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    VaultDoorParams *params;        /* 0x54 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);

int Lvl07VaultDoor_CanPlayerOpenDoor__FP4Moby(Moby *self)
{
    VaultDoorParams *params = self->params;
    int inside = params->innerTrigger != 0
        && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->innerTrigger, &g_pActivePlayer->pos);

    if (inside || params->lock == 0 || params->lock->mode == 2) {
        if (params->trigger != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos))
            return 1;
    }
    return 0;
}
