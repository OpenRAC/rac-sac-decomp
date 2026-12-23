/* Lvl07FallWave_TheyAllFallDown__FP4Moby -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Makes every living enemy of the wave start its fall and look towards the
 * player.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;        /* 0x30 */
} MobyType;

typedef struct GroupParams {
    Moby *members[1];       /* 0x00, as many as the group's count */
} GroupParams;

typedef struct WaveParams {
    Moby *group;            /* 0x00 */
} WaveParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[4];
    MobyType *type;         /* 0x40 */
    char pad_44;
    unsigned char count;    /* 0x45, number of members of a group */
    char pad_46[0xE];
    void *params;           /* 0x54 */
    char pad_58[0xC];
    unsigned int flags;     /* 0x64 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

extern void BoltThief_StartFall__FP4Moby(Moby *self);
extern void BoltThief_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *self, const VEC3 *point);
extern void StaticMidge_StartFall__FP4Moby(Moby *self);
extern void StaticMidge_SetSuspicionPoint__FP4MobyPC4VEC3(Moby *self, const VEC3 *point);

#define TYPE_BOLT_THIEF     0x0CAD4AF1
#define TYPE_STATIC_MIDGE   0xF29C4C65

void Lvl07FallWave_TheyAllFallDown__FP4Moby(Moby *self)
{
    WaveParams *params = self->params;
    unsigned int count = params->group->count;
    unsigned int i;

    for (i = 0; i < count; i++) {
        Moby *enemy = ((GroupParams *)params->group->params)->members[i];

        if (enemy->flags & 1) {
            switch (enemy->type->id) {
            case TYPE_BOLT_THIEF:
                BoltThief_StartFall__FP4Moby(enemy);
                BoltThief_SetSuspicionPoint__FP4MobyPC4VEC3(enemy, &g_pActivePlayer->pos);
                break;
            case TYPE_STATIC_MIDGE:
                StaticMidge_StartFall__FP4Moby(enemy);
                StaticMidge_SetSuspicionPoint__FP4MobyPC4VEC3(enemy, &g_pActivePlayer->pos);
                break;
            }
        }
    }
}
