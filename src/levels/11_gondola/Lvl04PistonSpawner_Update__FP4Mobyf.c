/* Lvl04PistonSpawner_Update__FP4Mobyf -- 644 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Spawns a piston boss each time the interval of the spawner has passed, in turn from
 * its own place and from the other one, or turned around when it has a second curve.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;
typedef struct Trigger Trigger;

typedef struct Curve Curve;

typedef struct Moby Moby;

typedef struct PistonSpawnerParams {
    float interval;                 /* 0x00 */
    float height;                   /* 0x04 */
    float waitTime;                 /* 0x08 */
    float riseTime;                 /* 0x0C */
    float slamTime;                 /* 0x10 */
    float maxSpin;                  /* 0x14 */
    float spinUpTime;               /* 0x18 */
    float spinTime;                 /* 0x1C */
    float restTime;                 /* 0x20 */
    Curve *curves[2];               /* 0x24 */
    float curveSpeed;               /* 0x2C */
    float field_30;                 /* 0x30 */
    int turn;                       /* 0x34 */
    unsigned char canPush;          /* 0x38 */
    unsigned char alternate;        /* 0x39 */
    char pad_3A[2];
    float squash;                   /* 0x3C */
    Moby *other;                    /* 0x40 */
    Moby *blossom;                  /* 0x44 */
    Trigger *trigger;               /* 0x48 */
    Trigger *hideTrigger;           /* 0x4C */
} PistonSpawnerParams;

struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x14];
    PistonSpawnerParams *params;    /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
};

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern void Lvl04PistonBoss_Spawn__FP7MATRIX4ffffffffP5CurveffUcfP4MobyP7Triggerb(MATRIX4 *m, float height,
    float waitTime, float riseTime, float slamTime, float maxSpin, float spinUpTime, float spinTime, float restTime,
    Curve *curve, float curveSpeed, float unused, unsigned char canPush, float squash, Moby *blossom,
    Trigger *hideTrigger, int alternate);

/* Copies a matrix, the forward row first. */
static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    out->row[2].x = in->row[2].x;
    out->row[2].y = in->row[2].y;
    out->row[2].z = in->row[2].z;
    out->row[2].w = in->row[2].w;
    out->row[0].x = in->row[0].x;
    out->row[0].y = in->row[0].y;
    out->row[0].z = in->row[0].z;
    out->row[0].w = in->row[0].w;
    out->row[1].x = in->row[1].x;
    out->row[1].y = in->row[1].y;
    out->row[1].z = in->row[1].z;
    out->row[1].w = in->row[1].w;
    out->row[3].x = in->row[3].x;
    out->row[3].y = in->row[3].y;
    out->row[3].z = in->row[3].z;
    out->row[3].w = in->row[3].w;
}

static __inline__ void Negate(VEC4 *out, const VEC4 *a)
{
    out->x = -a->x;
    out->y = -a->y;
    out->z = -a->z;
}

void Lvl04PistonSpawner_Update__FP4Mobyf(Moby *self, float dt)
{
    PistonSpawnerParams *params = self->params;

    self->timer += 1.0f;
    if (self->timer >= params->interval) {
        MATRIX4 matrix;

        CopyMatrix(&matrix, &self->matrix);
        self->timer = 0.0f;
        if (params->other != 0) {
            if (params->turn == 1) {
                params->turn = 0;
            } else {
                CopyMatrix(&matrix, &params->other->matrix);
                params->turn = 1;
            }
        } else if (params->curves[1] != 0) {
            if (params->turn == 1) {
                params->turn = 0;
            } else {
                params->turn = 1;
                Negate(&matrix.row[0], &self->matrix.row[0]);
                Negate(&matrix.row[1], &self->matrix.row[1]);
                Negate(&matrix.row[2], &self->matrix.row[2]);
            }
        }
        if (params->trigger == 0
            || TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_pActivePlayer->pos)) {
            Lvl04PistonBoss_Spawn__FP7MATRIX4ffffffffP5CurveffUcfP4MobyP7Triggerb(&matrix, params->height,
                params->waitTime, params->riseTime, params->slamTime, params->maxSpin, params->spinUpTime,
                params->spinTime, params->restTime, params->curves[params->turn], params->curveSpeed,
                params->field_30, params->canPush, params->squash, params->blossom, params->hideTrigger,
                params->alternate != 0);
        }
    }
}
