/* PLAYER_CollideWithCamera__FP6PLAYERfff -- 704 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Pushes the player out of the camera. The push never works against the player's own
 * movement and is no longer than that movement or half the given limit.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x134];
    VEC3 lastPos;                   /* 0x170 */
    char pad_17C[0xE8];
    unsigned int abilities;         /* 0x264 */
} PLAYER;

extern GlobalVars *pGV;
extern int CAMDRIVER_IsPassiveCamActive__Fv(void);
extern int CAMDRIVER_CollideWithCamera__FP4VEC3PC4VEC3f(VEC3 *out, const VEC3 *point, float radius);
extern float sqrtf(float x);

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Subtract(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, const VEC3 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void ScaleBy(VEC3 *v, float s)
{
    v->x *= s;
    v->y *= s;
    v->z *= s;
}

static __inline__ void Reject(VEC3 *out, const VEC3 *v, const VEC3 *n, float t)
{
    out->x = v->x - n->x * t;
    out->y = v->y - n->y * t;
    out->z = v->z - n->z * t;
}

static __inline__ float Min(float a, float b)
{
    return (a + b - __builtin_fabsf(b - a)) * 0.5f;
}

static __inline__ float Square(float a)
{
    return a * a;
}

void PLAYER_CollideWithCamera__FP6PLAYERfff(PLAYER *self, float dt, float radius, float limit)
{
    VEC3 hit;
    VEC3 push;
    VEC3 move;
    VEC3 dir;

    if (pGV->unk_42 == 0 && (self->abilities & 0x4000000) && CAMDRIVER_IsPassiveCamActive__Fv()) {
        if (CAMDRIVER_CollideWithCamera__FP4VEC3PC4VEC3f(&hit, &self->pos, radius)) {
            float pushSq;

            Subtract(&push, &hit, &self->pos);
            Subtract(&move, &self->pos, &self->lastPos);
            pushSq = Dot(&push, &push);
            if (pushSq > 9.5367431640625e-07f) {
                float along;
                float maxSq;

                Scale(&dir, &push, 1.0f / sqrtf(pushSq));
                along = Dot(&move, &dir);
                if (along > 0.0f) {
                    Reject(&push, &push, &dir, along);
                    pushSq = Dot(&push, &push);
                }
                maxSq = Min(Dot(&move, &move), Square(limit * 0.5f));
                if (pushSq > maxSq && pushSq > 9.5367431640625e-07f) {
                    ScaleBy(&push, sqrtf(maxSq / pushSq));
                }
            }
            Add(&self->pos, &self->pos, &push);
        }
    }
}
