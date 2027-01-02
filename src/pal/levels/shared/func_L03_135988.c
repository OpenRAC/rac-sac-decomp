/* func_L03_135988 -- 636 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Follows the look-ahead point of a path with a damped spring and returns the
 * smoothed point turned around the object by its yaw offset.
 */

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    VEC3 row[3];
} MATRIX3;

typedef struct {
    VEC4 row[4];
} MATRIX4;

typedef struct {
    float pos[3];            /* 0x00 */
    float vel[3];            /* 0x0C */
    float target[3];         /* 0x18 */
} VecSpring;

typedef struct {
    char pad_000[0x30];
    VEC3 pos;                /* 0x030 */
    char pad_03C[0xCC0];
    int path;                /* 0xCFC */
    float unk_D00;           /* 0xD00 */
    float unk_D04;           /* 0xD04 */
    float distance;          /* 0xD08 */
    char pad_D0C[0xB4];
    float lookAhead;         /* 0xDC0 */
    char pad_DC4[8];
    float yaw;               /* 0xDCC */
    char pad_DD0[4];
    VecSpring spring;        /* 0xDD4 */
    unsigned char valid;     /* 0xDF8 */
} Follower;

extern unsigned char g_grindrail_draw_rail;
extern int func_L03_135270(float *out, float f, float g, int a, float h, int b);
extern MATRIX4 *CAMDRIVER_GetWorldMatrix__Fv(void);
extern void VEC_ConstructRotYMat3__FP7MATRIX3f(MATRIX3 *matrix, float angle);
extern void VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(VEC3 *out, const MATRIX3 *m, const VEC3 *v);
extern void DEBUGDRAW_DrawSphere__FPC4VEC3fUi(const VEC3 *pos, float r, unsigned int color);

static __inline__ void Vec3Set(float *out, float x, float y, float z)
{
    out[0] = x;
    out[1] = y;
    out[2] = z;
}

static __inline__ void Vec3Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Vec3Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void Vec3Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Vec3AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *dir, float s)
{
    out->x = a->x + dir->x * s;
    out->y = a->y + dir->y * s;
    out->z = a->z + dir->z * s;
}

/* critically damped spring, one frame at a rate of 1/10, damped as at a rate of 1/6 */
static __inline__ void VecSpring_Update(VecSpring *spring)
{
    int i;

    for (i = 0; i < 3; i++) {
        float target = spring->target[i];
        float x = spring->pos[i] - target;
        float v = (spring->vel[i] + x * (2.5f * (1.0f / 25.0f))) * 0.8464817f;
        float d = v + x * 0.8464817f;

        spring->pos[i] = d + target;
        spring->vel[i] = v - d * (2.5f * (1.0f / 25.0f));
    }
}

static __inline__ void VecSpring_Reset(VecSpring *spring, const VEC3 *pos)
{
    spring->target[0] = pos->x;
    spring->target[1] = pos->y;
    spring->target[2] = pos->z;
    spring->pos[0] = pos->x;
    spring->pos[1] = pos->y;
    spring->pos[2] = pos->z;
    spring->vel[0] = spring->vel[1] = spring->vel[2] = 0.0f;
}

static __inline__ int EvaluatePath(VEC3 *out, const Follower *self, float ahead, int rail)
{
    return func_L03_135270((float *)out, self->distance + ahead, self->unk_D04, self->path, self->unk_D00, rail);
}

int func_L03_135988(VEC3 *out, Follower *self, int rail, const VEC3 *move)
{
    unsigned char wasValid;
    VEC3 delta;
    MATRIX3 turn;

    wasValid = self->valid;
    self->valid = EvaluatePath((VEC3 *)self->spring.target, self, self->lookAhead, rail);
    if (!self->valid)
        return 0;
    if (wasValid) {
        Vec3Add((VEC3 *)self->spring.pos, (VEC3 *)self->spring.pos, move);
        VecSpring_Update(&self->spring);
    } else {
        Vec3AddScaled(&delta, &self->pos, (VEC3 *)&CAMDRIVER_GetWorldMatrix__Fv()->row[2], self->lookAhead);
        VecSpring_Reset(&self->spring, &delta);
    }
    Vec3Sub(&delta, (VEC3 *)self->spring.pos, &self->pos);
    VEC_ConstructRotYMat3__FP7MATRIX3f(&turn, self->yaw);
    VEC_MulMat3Vec3__FP4VEC3PC7MATRIX3PC4VEC3(&delta, &turn, &delta);
    Vec3Add(out, &self->pos, &delta);
    if (g_grindrail_draw_rail)
        DEBUGDRAW_DrawSphere__FPC4VEC3fUi((VEC3 *)self->spring.pos, 0.25f, 0xFF00FFFF);
    return 1;
}
