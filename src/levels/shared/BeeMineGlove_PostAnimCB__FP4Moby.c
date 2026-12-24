/* BeeMineGlove_PostAnimCB__FP4Moby -- 852 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Releases the thrown bee mine when the animation has set the throw byte: takes
 * the start point from the hand or from bone 4, computes the horizontal speed
 * that reaches the landing point under gravity and spawns the mine.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1464D8.c.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 position;
} MATRIX4;

typedef struct {
    MATRIX4 matrix;
} Body;

typedef struct {
    char pad_000[0x260];
    Body *body;               /* 0x260 */
    char pad_264[0x38C - 0x264];
    unsigned char has_hand;   /* 0x38C */
    char pad_38D[3];
    VEC3 hand;                /* 0x390 */
    VEC3 hand_speed;          /* 0x39C */
    char pad_3A8[0xAB4 - 0x3A8];
    short state;              /* 0xAB4 */
} PLAYER;

typedef struct {
    PLAYER *player;
    VEC3 landing;
} State;

typedef struct {
    char pad_00[0x46];
    unsigned char throwing;  /* 0x46 */
    char pad_47[0x11];
    State *data;             /* 0x58 */
} Moby;

extern float D_L03_003D8878; /* gravity of the throw */
extern float D_L03_003D887C; /* speed when the target is not below */

extern float sqrtf(float x);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone, int flag, int t);
extern int BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(PLAYER *player, const MATRIX4 *source, const VEC3 *position,
                                                         const VEC3 *front, float speed, int flag);

static inline void Copy(VEC3 *d, const VEC3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

static inline void Scale(VEC3 *d, const VEC3 *s, float k)
{
    d->x = s->x * k;
    d->y = s->y * k;
    d->z = s->z * k;
}

static inline void Add(VEC3 *d, const VEC3 *s)
{
    d->x += s->x;
    d->y += s->y;
    d->z += s->z;
}

static inline void Sub(VEC3 *d, const VEC3 *a, const VEC3 *b)
{
    d->x = a->x - b->x;
    d->y = a->y - b->y;
    d->z = a->z - b->z;
}

static inline void AddScaled(VEC3 *d, const VEC4 *v, float k)
{
    d->x += v->x * k;
    d->y += v->y * k;
    d->z += v->z * k;
}

static inline float Dot(const VEC3 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static inline float Normalize(VEC3 *v)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (square < 9.5367431640625e-07f)
        return 0.0f;
    length = sqrtf(square);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
    return length;
}

static inline void Copy4(VEC4 *d, const VEC4 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
    d->w = s->w;
}

void BeeMineGlove_PostAnimCB__FP4Moby(Moby *o)
{
    if (o->throwing == 1) {
        State *state = o->data;
        PLAYER *player = state->player;
        Body *body = player->body;
        MATRIX4 joint;
        VEC4 point;
        VEC3 dir;
        float height;
        float distance;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(o, &joint, 4, 1, 0);
        if (player->has_hand) {
            Copy((VEC3 *)&point, &player->hand);
            Scale(&dir, &player->hand_speed, 0.02f);
            Add((VEC3 *)&point, &dir);
        } else {
            Copy4(&point, &joint.position);
            AddScaled((VEC3 *)&point, &joint.forward, -0.1f);
            AddScaled((VEC3 *)&point, &joint.right, 0.4f);
            if (player->state == 1)
                point.y += 0.1f;
        }
        Sub(&dir, &state->landing, (VEC3 *)&point);
        height = Dot(&dir, &body->matrix.up);
        AddScaled(&dir, &body->matrix.up, -height);
        distance = Normalize(&dir);
        if (height >= 0.0f)
            BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(player, &body->matrix, (VEC3 *)&point, &dir, D_L03_003D887C, 0);
        else {
            float speed = distance / sqrtf(height * -4.0f / D_L03_003D8878);

            BeeMine_Spawn__FP6PLAYERPC7MATRIX4PC4VEC3T2fb(player, &body->matrix, (VEC3 *)&point, &dir, speed, 0);
        }
        o->throwing = 0;
    }
}
