/* Lvl07Pipe_CheckForClank__FP4Moby -- 612 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * While the linked lid is still in place, hurts Clank when he is inside the trigger of the
 * pipe and pushes him toward the other end. As in the retail code, an unsigned field is
 * converted and tested for being at least zero, which always holds, and the position of
 * the pipe is copied to a local that is never read.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
} Moby;

typedef struct Trigger Trigger;

typedef struct PipeParams {
    Moby *lid;                      /* 0x00 */
    const Trigger *trigger;         /* 0x04 */
    Moby *target;                   /* 0x08 */
} PipeParams;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x238];
    float hitPoints;                /* 0x274 */
    char pad_278[0x14];
    unsigned int recovering;        /* 0x28C */
    char pad_290[0x38];
    VEC3 push;                      /* 0x2C8 */
} PLAYER;

typedef struct HitPoints {
    float current;                  /* 0x00 */
    float max;                      /* 0x04 */
} HitPoints;

extern PLAYER *g_pActivePlayer;
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const Trigger *trigger, const VEC3 *point);
extern float sqrtf(float x);
extern HitPoints PLAYER_GetHitPoints__Fv(void);
extern void GLOBALVARS_ResetBoltMultiplier__Fv(void);
extern void HUD_ShowHealth__Fi(int frames);

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* The unit vector of a direction, or the fallback when the direction is almost zero. */
static __inline__ void NormalizeOr(VEC3 *out, const VEC3 *v, const VEC3 *fallback)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        out->x = fallback->x;
        out->y = fallback->y;
        out->z = fallback->z;
    } else {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        out->x = scale * v->x;
        out->y = scale * v->y;
        out->z = scale * v->z;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *v, float scale)
{
    out->x += v->x * scale;
    out->y += v->y * scale;
    out->z += v->z * scale;
}

static __inline__ void CopyVec4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

/* The pipe never takes the last hit points. */
static __inline__ void TakeHitPoints(PLAYER *player, HitPoints hitPoints)
{
    if (hitPoints.current > 3.0f && (float)player->recovering >= 0.0f)
        player->hitPoints = hitPoints.current - 3.0f;
}

static __inline__ void Hurt(PLAYER *player, const VEC4 *source)
{
    VEC4 position;

    CopyVec4(&position, source);
    TakeHitPoints(player, PLAYER_GetHitPoints__Fv());
    GLOBALVARS_ResetBoltMultiplier__Fv();
    HUD_ShowHealth__Fi(75);
}

void Lvl07Pipe_CheckForClank__FP4Moby(Moby *self)
{
    PipeParams *params = self->params;

    if (params->lid->mode == 0) {
        PLAYER *player = g_pActivePlayer;

        if (TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &player->pos)) {
            VEC3 direction;

            Sub(&direction, (const VEC3 *)&params->target->matrix.row[3], (const VEC3 *)&self->matrix.row[3]);
            NormalizeOr(&direction, &direction, (const VEC3 *)&params->target->matrix.row[2]);
            AddScaled(&player->push, &direction, 0.3f);
            Hurt(player, &self->matrix.row[3]);
        }
    }
}
