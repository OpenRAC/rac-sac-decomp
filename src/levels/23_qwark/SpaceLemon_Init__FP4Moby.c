/* SpaceLemon_Init__FP4Moby -- 384 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Aims the lemon at the kudzu eye: stores the normalized horizontal direction
 * toward the eye and a speed from its distance, then hides the object and
 * sets its alpha to full.
 */

typedef struct VEC2 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
} VEC2;

typedef struct VEC3 {
    float x;                    /* 0x00 */
    float y;                    /* 0x04 */
    float z;                    /* 0x08 */
} VEC3;

typedef struct ApeObj {
    char pad_00[0xA0];
    unsigned long long pad_A0 : 41;
    unsigned long long alpha : 8;
    unsigned long long rest : 15;
} ApeObj;

typedef struct SpaceLemonState {
    char pad_00[0x18];
    VEC2 direction;             /* 0x18 */
    float rate;                 /* 0x20 */
} SpaceLemonState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x10];
    ApeObj *object;             /* 0x4C */
    char pad_50[0x8];
    SpaceLemonState *state;     /* 0x58 */
    int unk_5C;                 /* 0x5C */
    char pad_60[0xC];
    unsigned int color;         /* 0x6C */
} Moby;

extern Moby *KudzuEye_GetMoby__Fv(void);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern float sqrtf(float x);

static __inline__ void Set(VEC2 *out, const VEC3 *to, const VEC3 *from)
{
    out->x = to->x - from->x;
    out->y = to->z - from->z;
}

/* Normalizes a flat vector and returns the length it had. */
static __inline__ float Normalize(VEC2 *v)
{
    float t = v->x * v->x + v->y * v->y;
    float length;

    if (t < 9.5367431640625e-7f) {
        return 0.0f;
    }
    length = sqrtf(t);
    t = 1.0f / length;
    v->x = t * v->x;
    v->y = t * v->y;
    return length;
}

static __inline__ void SetAlpha(ApeObj *object, unsigned char alpha)
{
    object->alpha = alpha;
}

int SpaceLemon_Init__FP4Moby(Moby *self)
{
    SpaceLemonState *state = self->state;
    Moby *eye = KudzuEye_GetMoby__Fv();
    float distance;

    Set(&state->direction, &eye->pos, &self->pos);
    distance = Normalize(&state->direction);
    state->rate = 1.0f / (distance - 10.0f - 4.0f);
    if (self->object != 0) {
        SetVisible__6ApeObjbT1(self->object, 0, 0);
    }
    if (self->unk_5C != 0) {
        return -1;
    }
    if (self->object != 0) {
        SetAlpha(self->object, 0xFF);
    }
    self->color = 0xFFFFFFFF;
    return 1;
}
