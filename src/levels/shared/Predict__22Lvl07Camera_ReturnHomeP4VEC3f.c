/* Predict__22Lvl07Camera_ReturnHomeP4VEC3f -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Predicts where the camera will be after some frames while it moves toward its
 * target point at constant speed.
 */

typedef struct VEC2 {
    float x;
    float y;
} VEC2;

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct CameraParams {
    VEC2 target;            /* 0x00 */
} CameraParams;

typedef struct StateData {
    char pad_00[0x8];
    int substate;           /* 0x08 */
} StateData;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x18];
    CameraParams *params;   /* 0x54 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    StateData *data;        /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct State {
    int field_00;
    StateOwner *owner;      /* 0x04 */
} State;

extern float sqrtf(float x);
extern float D_L01_002ACC50;

static __inline__ void CopyPosition(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Subtract(VEC2 *out, const VEC2 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->z;
}

static __inline__ void SetLength(VEC2 *v, float length)
{
    float scale = v->x * v->x + v->y * v->y;

    if (scale < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(scale);
    v->x = scale * v->x;
    v->y = scale * v->y;
}

void Predict__22Lvl07Camera_ReturnHomeP4VEC3f(State *self, VEC3 *out, float frames)
{
    Moby *moby = self->owner->moby;
    StateData *data = self->owner->data;
    CameraParams *params = moby->params;

    CopyPosition(out, &moby->pos);
    if (data->substate == 0) {
        VEC2 move;

        Subtract(&move, &params->target, &moby->pos);
        SetLength(&move, frames * D_L01_002ACC50);
        out->x += move.x;
        out->z += move.y;
    }
}
