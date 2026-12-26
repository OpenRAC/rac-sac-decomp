/* Begin__16BoltThief_Patrol -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the patrol from the thief's own position, walking.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 right, up, forward, pos; } MATRIX4;

typedef struct CurvePoint {
    VEC3 pos;                         /* +0x00 */
    int pause;                        /* +0x0C */
} CurvePoint;

typedef struct Curve {
    int count;                        /* +0x00 */
    CurvePoint *points;               /* +0x04 */
} Curve;

typedef struct PatrolParams {
    char pad_00[0x3E];
    unsigned char turnAtEnds;         /* +0x3E */
    char pad_3F[1];
    const Curve *curve;               /* +0x40 */
} PatrolParams;

typedef struct BoltThiefContent {
    char pad_00[0x78];
    MATRIX4 homeMatrix;               /* +0x78 */
} BoltThiefContent;

typedef struct Moby {
    MATRIX4 matrix;                   /* +0x00 */
    char pad_40[0x14];
    PatrolParams *params;             /* +0x54 */
    BoltThiefContent *content;        /* +0x58 */
} Moby;

typedef struct PatrolData {
    VEC3 target;                      /* +0x00 */
    float turnSpeed;                  /* +0x0C */
    float turnAngle;                  /* +0x10 */
    unsigned int substate;            /* +0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    PatrolData *data;                 /* +0x0C */
    Moby *moby;                       /* +0x10 */
} StateMachine;

typedef struct BoltThief_Patrol {
    int unk_00;
    StateMachine *machine;            /* +0x04 */
    const void *vtbl;                 /* +0x08 */
    unsigned char forwards;           /* +0x0C */
    unsigned char point;              /* +0x0D */
} BoltThief_Patrol;

extern void ChangeSubstate__16BoltThief_PatrolUi(BoltThief_Patrol *self, unsigned int substate);

static __inline__ void CopyPos(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__16BoltThief_Patrol(BoltThief_Patrol *self)
{
    Moby *moby = self->machine->moby;
    PatrolData *data = self->machine->data;

    CopyPos(&data->target, &moby->matrix.pos);
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    ChangeSubstate__16BoltThief_PatrolUi(self, 0);
}
