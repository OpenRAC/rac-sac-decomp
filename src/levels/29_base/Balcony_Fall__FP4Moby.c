/* Balcony_Fall__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tips the falling balcony over in place by a tenth of a radian and keeps the player out
 * of its trigger. Returns whether it has tipped all the way.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    VEC3 right;                     /* 0x00 */
    float right_w;                  /* 0x0C */
    VEC3 up;                        /* 0x10 */
    float up_w;                     /* 0x1C */
    VEC3 forward;                   /* 0x20 */
    float forward_w;                /* 0x2C */
    VEC3 pos;                       /* 0x30 */
    float pos_w;                    /* 0x3C */
    struct MobyType *type;          /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

typedef struct MobyPtrCircularArray3 {
    struct Moby *slots[3];          /* 0x00 */
    int head;                       /* 0x0C */
    int tail;                       /* 0x10 */
} MobyPtrCircularArray3;

/* A bounded object's entry in the world grid. */
typedef struct WorldGridIntersectResult {
    unsigned short cell;            /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
    const struct Moby *owner;       /* 0x04 */
} WorldGridIntersectResult;

typedef struct BalconyState {
    MobyPtrCircularArray3 queue;    /* 0x00 */
    WorldGridIntersectResult link;  /* 0x14 */
    float angle;                    /* 0x1C */
} BalconyState;

typedef struct BalconyParams {
    char pad_00[8];
    void *trigger;                  /* 0x08 */
} BalconyParams;

typedef struct PLAYER {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
} PLAYER;

typedef struct PlayerPtr {
    PLAYER *player;                 /* 0x00 */
} PlayerPtr;

extern PlayerPtr g_pActivePlayer;
extern void VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(void *matrix, float x, float y, float z,
                                                        float angle);
extern void Balcony_Moved__FP4Moby(Moby *self);
extern void TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(void *trigger, float *x, float *z);

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Balcony_Fall__FP4Moby(Moby *self)
{
    BalconyState *state = self->state;
    BalconyParams *params = self->params;
    VEC3 pos;

    CopyVector(&pos, &self->pos);
    VEC_rotateMatrix4AroundAxis__FP7MATRIX4ffff(self, self->forward.x, self->forward.y,
                                                self->forward.z, 0.1f);
    CopyVector(&self->pos, &pos);
    state->angle += 0.1f;
    Balcony_Moved__FP4Moby(self);
    TRIGGER_ClampPointOutsideXZ__FPC7TriggerPfT1(params->trigger, &g_pActivePlayer.player->pos.x,
                                                 &g_pActivePlayer.player->pos.z);
    return state->angle >= 1.41371667f;
}
