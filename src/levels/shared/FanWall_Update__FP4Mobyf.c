/* FanWall_Update__FP4Mobyf -- 108 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the player out of the trigger volume of a fan wall.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;

typedef struct Moby {
    char pad_00[0x54];
    struct FanWallParams *params;           /* 0x54 */
} Moby;

typedef struct FanWallParams {
    Moby *trigger;                          /* 0x00 */
} FanWallParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC4 pos;                               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *trigger, const VEC4 *point);
extern void TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(const Moby *trigger, VEC4 *point);
extern void PLAYER_SetPosition__FPC4VEC3(const VEC4 *position);

static __inline__ void CopyXYZ(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void FanWall_Update__FP4Mobyf(Moby *self, float deltaTime)
{
    FanWallParams *params = self->params;
    VEC4 pos;

    CopyXYZ(&pos, &g_pActivePlayer->pos);
    if (TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(params->trigger, &pos)) {
        TriggerCollection_ClampPointOutsideXZ__FPC4MobyP4VEC4(params->trigger, &pos);
        PLAYER_SetPosition__FPC4VEC3(&pos);
    }
}
