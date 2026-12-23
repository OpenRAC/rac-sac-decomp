/* Begin__19Arena4Camera_Patrol -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the patrol from the camera's current position with cleared progress,
 * and switches the bottom part of the camera to mode 1.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                               /* 0x30 */
    char pad_3C[0x9];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    struct CameraParams *params;            /* 0x54 */
} Moby;

typedef struct CameraParams {
    char pad_00[0x34];
    Moby *bottom;                           /* 0x34 */
} CameraParams;

/* What the patrol state keeps between two frames. */
typedef struct PatrolMemory {
    VEC3 pos;                               /* 0x00 */
    int unk_0C;                             /* 0x0C */
    int unk_10;                             /* 0x10 */
    int unk_14;                             /* 0x14 */
    int unk_18;                             /* 0x18 */
} PatrolMemory;

typedef struct StateMachine {
    char pad_00[0xC];
    PatrolMemory *memory;                   /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct Arena4Camera_Patrol {
    int unk_00;                             /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
} Arena4Camera_Patrol;

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void Begin__19Arena4Camera_Patrol(Arena4Camera_Patrol *self)
{
    Moby *moby = self->machine->moby;
    PatrolMemory *memory = self->machine->memory;
    CameraParams *params = moby->params;

    CopyVec3(&memory->pos, &moby->pos);
    memory->unk_0C = 0;
    memory->unk_10 = 0;
    memory->unk_18 = 0;
    memory->unk_14 = 0;
    params->bottom->mode = 1;
}
