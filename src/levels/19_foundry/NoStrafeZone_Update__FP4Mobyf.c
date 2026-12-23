/* NoStrafeZone_Update__FP4Mobyf -- 192 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forbids strafing while the player stands in one of the zone's triggers,
 * unless one of the exclusion triggers contains the player too.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct NoStrafeZoneParams {
    void *zones[4];             /* 0x00 */
    void *exclusions[4];        /* 0x10 */
} NoStrafeZoneParams;

typedef struct Moby {
    char pad_00[0x54];
    NoStrafeZoneParams *params; /* 0x54 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x11F0 - 0x3C];
    unsigned int flags;         /* 0x11F0 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const void *point);

void NoStrafeZone_Update__FP4Mobyf(Moby *moby, float dt)
{
    NoStrafeZoneParams *params = moby->params;
    PLAYER *player = g_pActivePlayer;
    const VEC3 *pos = &player->pos;
    unsigned int i;

    for (i = 0; i < 4; i++) {
        if (params->exclusions[i] != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->exclusions[i], pos))
            return;
    }
    for (i = 0; i < 4; i++) {
        if (params->zones[i] != 0
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->zones[i], pos)) {
            player->flags |= 4;
            return;
        }
    }
}
