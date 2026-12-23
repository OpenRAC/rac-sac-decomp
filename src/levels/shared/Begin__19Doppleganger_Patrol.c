/* Begin__19Doppleganger_Patrol -- 296 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts the patrol: after an interruption the path is resumed at the node next
 * to the closest one, then the smoothed target is reset to the position.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct Moby {
    VEC4 right;                             /* 0x00 */
    VEC4 forward;                           /* 0x10 */
    VEC4 up;                                /* 0x20 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[8];
    struct MobyAnim *anim;                  /* 0x48 */
    char pad_4C[8];
    struct DopplegangerParams *params;      /* 0x54 */
    struct DopplegangerState *state;        /* 0x58 */
    char pad_5C[8];
    int flags;                              /* 0x64 */
} Moby;

typedef struct CurvePoint {
    VEC3 pos;                               /* 0x00 */
    int pause;                              /* 0x0C */
} CurvePoint;

typedef struct Curve {
    int field_00;
    CurvePoint *points;                     /* 0x04 */
    char pad_08[0xC];
    unsigned short count;                   /* 0x14 */
} Curve;

typedef struct DopplegangerParams {
    char pad_00[0x3E];
    unsigned char reverseAtEnd;             /* 0x3E */
    char pad_3F[1];
    const Curve *path;                      /* 0x40 */
} DopplegangerParams;

typedef struct DopplegangerState {
    char pad_00[0x9C];
    unsigned char leftPath;                 /* 0x9C */
} DopplegangerState;

typedef struct PatrolData {
    VEC3 target;                            /* 0x00 */
    float turnSpeed;                        /* 0x0C */
    float turnAngle;                        /* 0x10 */
    unsigned int substate;                  /* 0x14 */
} PatrolData;

typedef struct StateMachine {
    char pad_00[0xC];
    struct PatrolData *data;            /* 0x0C */
    Moby *moby;                             /* 0x10 */
} StateMachine;

typedef struct PatrolConfig {
    unsigned int moveAnim;                  /* 0x00 */
    unsigned int pauseAnim;                 /* 0x04 */
    const struct MoveConfig *move;          /* 0x08 */
} PatrolConfig;

typedef struct Doppleganger_Patrol {
    const void *vtable;                     /* 0x00 */
    StateMachine *machine;                  /* 0x04 */
    char pad_08[4];
    const PatrolConfig *config;             /* 0x0C */
    unsigned char backwards;                /* 0x10 */
    char pad_11[1];
    unsigned char node;                     /* 0x12 */
} Doppleganger_Patrol;

extern void ChangeSubstate__19Doppleganger_PatrolUi(Doppleganger_Patrol *self, unsigned int substate);

static __inline__ float DistanceSquared(const VEC4 *a, const VEC3 *b)
{
    float dx = a->x - b->x;
    float dy = a->y - b->y;
    float dz = a->z - b->z;

    return dx * dx + dy * dy + dz * dz;
}

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Begin__19Doppleganger_Patrol(Doppleganger_Patrol *self)
{
    Moby *moby = self->machine->moby;
    PatrolData *data = self->machine->data;
    DopplegangerState *state = moby->state;
    DopplegangerParams *params = moby->params;

    if (state->leftPath) {
        float best = 1e30f;
        unsigned short last = params->path->count - 1;
        unsigned int i;

        for (i = 0; i <= last; i++) {
            float distance = DistanceSquared(&moby->pos, &params->path->points[i].pos);

            if (distance < best) {
                best = distance;
                if (self->backwards) {
                    if (i == 0) self->node = last;
                    else self->node = i - 1;
                } else {
                    if (i == last) self->node = 0;
                    else self->node = i + 1;
                }
            }
        }
        state->leftPath = 0;
    }
    CopyPosition(&data->target, &moby->pos);
    data->turnSpeed = 0.0f;
    data->turnAngle = 0.0f;
    ChangeSubstate__19Doppleganger_PatrolUi(self, 0);
}
