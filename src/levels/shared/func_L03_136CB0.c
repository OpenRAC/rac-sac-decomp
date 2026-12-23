/* func_L03_136CB0 -- 900 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the front of a grinding player forward in small sphere steps, and when
 * it meets a wall damages what stands there and puts the player back on the rail.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct {
    VEC4 row[3];
    VEC3 pos;                /* 0x30 */
    float unk_3C;
} MATRIX4;

typedef struct {
    MATRIX4 matrix;          /* 0x000 */
    char pad_40[0x220];
    int moby;                /* 0x260 */
} PLAYER;

typedef struct {
    VEC3 normal;             /* 0x00 */
    unsigned short flags;    /* 0x0C */
    unsigned short unk_0E;
    int moby;                /* 0x10 */
    int type;                /* 0x14 */
    char pad_18[8];
} CollSurfaceInfo;

extern const VEC3 D_L03_002D8B58;

extern float sqrtf(float x);
extern float ceilf(float x);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *out, CollSurfaceInfo *info, const VEC3 *center,
    float radius, int a, int b, int c, unsigned int d, int e);
extern int IntersectRayWithSphere__FPfPC4VEC3T1fT1f(float *t, const VEC3 *origin, const VEC3 *dir, float maxT, const VEC3 *center, float r2);
extern int func_L03_1366C8(const VEC3 *pos, float radius, int a, float damage, int b, const VEC3 *dir, int c, int d);
extern int func_L03_136AD0(PLAYER *player, void *path, float distance);
extern int func_L03_136960(PLAYER *player, float amount);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC3 *out, float s, const VEC3 *v)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void PointOnRay(VEC3 *out, const VEC3 *origin, const VEC3 *dir, float t)
{
    float x = dir->x * t;
    float y = dir->y * t;
    float z = dir->z * t;

    out->x = origin->x + x;
    out->y = origin->y + y;
    out->z = origin->z + z;
}

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

void func_L03_136CB0(PLAYER *player, const VEC3 *move, void *path)
{
    VEC3 offset;
    VEC3 front;
    VEC3 start;
    VEC3 dir;
    VEC3 step;
    VEC3 pos;
    VEC3 contact;
    CollSurfaceInfo info;
    float t;
    float distance;
    int steps;
    int i;
    int blocked;

    VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&offset, &player->matrix, &D_L03_002D8B58);
    Add(&front, &player->matrix.pos, &offset);
    Sub(&start, &front, move);
    distance = Length(move);
    if (!(distance < 0.0009765625f)) {
        float count;

        blocked = 0;
        Scale(&dir, 1.0f / distance, move);
        count = ceilf(distance * 2.5f);
        steps = (int)count;
        Scale(&step, 1.0f / count, move);
        pos = start;
        for (i = 0; i < steps; i++) {
            float hit;

            Add(&pos, &pos, &step);
            hit = MOBYCOLL_IntersectSphereWithWorld__FP4VEC3P15CollSurfaceInfoPC4VEC3fiiiUib(&contact, &info, &pos, 0.4f, 0x68, 0, 0, 0, 1);
            if (info.type == 1 && (info.flags & 0x100)) {
                continue;
            }
            if (0.4f - hit >= 0.1f && IntersectRayWithSphere__FPfPC4VEC3T1fT1f(&t, &start, &dir, distance, &contact, 0.4f * 0.4f)) {
                PointOnRay(&pos, &start, &dir, t);
                blocked = 1;
                break;
            }
        }
        if (blocked) {
            func_L03_1366C8(&contact, 0.4f, 2, 1.0f, 1, &dir, player->moby, 0);
            Sub(&player->matrix.pos, &pos, &offset);
            func_L03_136AD0(player, path, distance);
            func_L03_136960(player, 1.0f);
        }
    }
}
