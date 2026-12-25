/* HandleDamage__15ArenaPathFollowf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby -- 172 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * An enemy that is hit on its path far from its target stops following the path
 * for a while.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

struct AnimData;

typedef struct Curve {
    char pad_00[0x4];
    VEC4 *points;                    /* 0x04 */
    int field_08;                    /* 0x08 */
} Curve;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                        /* 0x30 */
} Moby;

typedef struct PathFollowData {
    VEC3 target;                     /* 0x00 */
    int field_0C;                    /* 0x0C */
    int field_10;                    /* 0x10 */
    char pad_14[0x4];
    unsigned char node;              /* 0x18 */
} PathFollowData;

typedef struct StateMachine {
    char pad_00[0x4];
    struct ArenaPathFollow *current; /* 0x04 */
    char pad_08[0x4];
    PathFollowData *data;            /* 0x0C */
    Moby *moby;                      /* 0x10 */
} StateMachine;

typedef struct ArenaPathFollowConfig {
    float damageDistanceSq;          /* 0x00 */
    int damageDelay;                 /* 0x04 */
    char pad_08[0x8];
    const struct AnimData *anim;     /* 0x10 */
} ArenaPathFollowConfig;

typedef struct ArenaPathFollow {
    char pad_00[0x4];
    StateMachine *machine;           /* 0x04 */
    char pad_08[0x8];
    const ArenaPathFollowConfig *config; /* 0x10 */
    int delay;                       /* 0x14 */
    Curve *path;                     /* 0x18 */
    char pad_1C[0x4];
    unsigned char field_20;          /* 0x20 */
} ArenaPathFollow;

extern void ENEMYTARGET_GetTargetPos__FUiP4VEC3(unsigned int target, VEC3 *pos);

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float LengthSq(const VEC3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

int HandleDamage__15ArenaPathFollowf14MobyDamageType18MobyDamageStrengthPC4VEC4T4P4Moby(ArenaPathFollow *self,
    float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source)
{
    if (self->machine->current == self) {
        Moby *moby = self->machine->moby;
        VEC3 offset;

        ENEMYTARGET_GetTargetPos__FUiP4VEC3(0, &offset);
        Subtract(&offset, &moby->pos, &offset);
        if (LengthSq(&offset) > self->config->damageDistanceSq)
            self->delay = self->config->damageDelay;
    }
    return -1;
}
