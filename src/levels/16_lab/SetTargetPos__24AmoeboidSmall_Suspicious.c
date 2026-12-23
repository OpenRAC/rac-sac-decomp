/* SetTargetPos__24AmoeboidSmall_Suspicious -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Picks a random point in a circle around the home of the enemy and makes it the
 * navigation target.
 *
 * Adapted from rac-sac-decomp src/levels/16_lab/Update__24AmoeboidSmall_Suspiciousf.c.
 */

typedef unsigned int u32;

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

struct Navigate;

typedef struct EnemyData {
    char pad_00[0x48];
    VEC2 home;                              /* 0x48 */
} EnemyData;

typedef struct Moby {
    char pad_00[0x58];
    EnemyData *data;                        /* 0x58 */
} Moby;

typedef struct StateMachine {
    char pad_00[0x10];
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct AmoeboidSmall_Suspicious {
    int f0;                                 /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    const void *vtbl;                       /* 0x08 */
    const void *params;                     /* 0x0C */
    struct Navigate *navigate;              /* 0x10 */
} AmoeboidSmall_Suspicious;

extern const float D_L16_00275C80;
extern int rand(void);
extern float sqrtf(float x);
extern void *memset(void *dst, int value, u32 size);
extern int Navigate_SetTargetPos__FP8NavigatePC4VEC3b(struct Navigate *navigate, const VEC3 *pos, int now);

static __inline__ float RandomIn(float min, float max)
{
    float range = max - min;
    float amount = (float)rand() * 4.656612873077393e-10f;

    return min + range * amount;
}

void SetTargetPos__24AmoeboidSmall_Suspicious(AmoeboidSmall_Suspicious *self)
{
    EnemyData *data = self->machine->moby->data;
    VEC3 pos;
    float limit;

    memset(&pos, 0, sizeof(pos));
    pos.z = RandomIn(-D_L16_00275C80, D_L16_00275C80);
    limit = sqrtf(D_L16_00275C80 * D_L16_00275C80 - pos.z * pos.z);
    pos.x = RandomIn(-limit, limit);
    pos.x += data->home.x;
    pos.z += data->home.y;
    Navigate_SetTargetPos__FP8NavigatePC4VEC3b(self->navigate, &pos, 1);
}
