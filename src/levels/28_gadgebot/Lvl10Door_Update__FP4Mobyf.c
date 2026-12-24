/* Lvl10Door_Update__FP4Mobyf -- 492 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Swings the door open by a quarter turn, waits until the moby it watches is
 * on the far side, then swings it on by another quarter turn.
 */

typedef struct VEC2 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
} VEC2;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct DoorParams {
    int unk_00;                     /* 0x00 */
    struct Moby *target;            /* 0x04 */
} DoorParams;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    DoorParams *params;             /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
    char pad_74[0xC];
} Moby;

extern float sqrtf(float x);
extern MATRIX4 *LEVEL_GetBackupMobyMatrix__FPC4Moby(const Moby *moby);
extern void Lvl10Door_SetDoorRotation__FP4Mobyf(Moby *self, float angle);

static __inline__ float LengthSq(const VEC2 *v)
{
    return v->x * v->x + v->y * v->y;
}

/* Scales a vector to a length unless it is almost zero. */
static __inline__ void SetLength(VEC2 *out, const VEC2 *in, float length)
{
    float scale = LengthSq(in);

    if (scale < 9.53674316e-07f)
        return;
    scale = length / sqrtf(scale);
    out->x = scale * in->x;
    out->y = scale * in->y;
}

void Lvl10Door_Update__FP4Mobyf(Moby *self, float dt)
{
    MATRIX4 *closed = LEVEL_GetBackupMobyMatrix__FPC4Moby(self);
    DoorParams *params = self->params;

    if (self->mode == 0) {
        self->timer += 0.1f;
        if (self->timer >= 1.57079637f)
            self->timer = 1.57079637f;
        Lvl10Door_SetDoorRotation__FP4Mobyf(self, self->timer);
        if (self->timer >= 1.57079637f)
            self->mode = 1;
    } else if (self->mode == 1) {
        Moby *target = params->target;
        VEC2 dir;

        dir.x = target->matrix.pos.x - self->matrix.pos.x;
        dir.y = target->matrix.pos.z - self->matrix.pos.z;
        SetLength(&dir, &dir, 1.0f);
        if (dir.x * closed->forward.x + dir.y * closed->forward.z >= 0.0f) {
            self->timer = 0.0f;
            self->mode = 2;
        }
    } else if (self->mode == 2) {
        self->timer += 0.1f;
        if (self->timer >= 1.57079637f)
            self->timer = 1.57079637f;
        Lvl10Door_SetDoorRotation__FP4Mobyf(self, self->timer + 1.57079637f);
        if (self->timer >= 1.57079637f)
            self->flags |= 0x10;
    }
}
