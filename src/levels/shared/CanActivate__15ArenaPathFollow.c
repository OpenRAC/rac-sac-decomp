/* CanActivate__15ArenaPathFollow -- 96 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The behaviour can start when no delay runs and a path is held or free.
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

extern Curve *Arena5Controller_GetPath__FP4Moby(Moby *moby);
extern void Arena5Controller_ReleasePath__FP5Curve(Curve *path);

int CanActivate__15ArenaPathFollow(ArenaPathFollow *self)
{
    Moby *moby;

    if (self->delay != 0)
        return 0;
    moby = self->machine->moby;
    if (self->machine->current == self) {
        if (self->path == 0)
            return 0;
    } else {
        Curve *path = Arena5Controller_GetPath__FP4Moby(moby);

        if (path == 0)
            return 0;
        Arena5Controller_ReleasePath__FP5Curve(path);
    }
    return 1;
}
