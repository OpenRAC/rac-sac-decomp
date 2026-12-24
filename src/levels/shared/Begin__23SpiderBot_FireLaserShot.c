/* Begin__23SpiderBot_FireLaserShot -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Clears the laser and its particle counters, then begins the common attack.
 */

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Line_Group {
    char pad_00[0x60];
} Line_Group;

typedef struct LaserData {
    char pad_000[8];
    unsigned int flags;             /* 0x008 */
    char pad_00C[0x14];
    Line_Group beam[3];             /* 0x020 */
    float angle;                    /* 0x140 */
    float turnSpeed;                /* 0x144 */
    unsigned char firing;           /* 0x148 */
    MATRIX4 gunMatrix;              /* 0x14C */
    VEC4 start;                     /* 0x18C */
    VEC4 end;                       /* 0x19C */
    float emitEnd;                  /* 0x1AC */
    float emitStart;                /* 0x1B0 */
} LaserData;

typedef struct Moby Moby;

typedef struct StateMachine {
    char pad_00[0xC];
    LaserData *data;                /* 0x0C */
    Moby *moby;                     /* 0x10 */
} StateMachine;

typedef struct SpiderBot_FireLaserShot {
    int unk_00;                     /* 0x00 */
    StateMachine *machine;          /* 0x04 */
} SpiderBot_FireLaserShot;

extern void Begin__19ArenaFireProjectile(SpiderBot_FireLaserShot *self);

void Begin__23SpiderBot_FireLaserShot(SpiderBot_FireLaserShot *self)
{
    LaserData *data = self->machine->data;

    data->firing = 0;
    data->emitEnd = 0.0f;
    data->emitStart = 0.0f;
    Begin__19ArenaFireProjectile(self);
}
