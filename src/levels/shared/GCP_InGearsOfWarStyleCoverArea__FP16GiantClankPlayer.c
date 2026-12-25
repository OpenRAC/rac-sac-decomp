/* GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Reports whether the player stands inside one of the cover trigger volumes.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct GiantClankParams {
    struct Moby *coverTriggers;     /* 0x00 */
} GiantClankParams;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[0x54 - 0x3C];
    GiantClankParams *params;       /* 0x54 */
} Moby;

typedef struct GiantClankPlayer {
    char pad_000[0x260];
    Moby *moby;                     /* 0x260 */
} GiantClankPlayer;

extern int TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(const Moby *triggers, const VEC3 *pos);

int GCP_InGearsOfWarStyleCoverArea__FP16GiantClankPlayer(GiantClankPlayer *self)
{
    Moby *moby = self->moby;

    return TriggerCollection_CheckPointInside__FPC4MobyPC4VEC3(moby->params->coverTriggers, &moby->pos) != 0;
}
