/* Lvl03Armor_Update__FP4Mobyf -- 1008 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Swings the armour's axe down with a trail and a camera shake, holds it there for a
 * moment, then lifts it back and ends the trail; the eyes glow with the swing.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];
} MATRIX3;

typedef struct RIBBON_LinearPoint {
    VEC3 pos;                       /* 0x00 */
    VEC3 direction;                 /* 0x0C */
    float scale;                    /* 0x18 */
    float unk_1C;                   /* 0x1C */
} RIBBON_LinearPoint;

struct PAR_Group;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x5];
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0x11];
    struct PAR_Group *state;        /* 0x58 */
    char pad_5C[0x8];
    unsigned int flags;             /* 0x64 */
    char pad_68[0x8];
    float time;                     /* 0x70 */
} Moby;

extern const VEC3 D_L07_00299C98;

extern float sqrtf(float x);
extern void VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(MATRIX3 *m, const VEC3 *axis, float angle);
extern void VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(MATRIX4 *output, const MATRIX4 *input, const MATRIX3 *rotation);
extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e, float f);
extern void RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(struct PAR_Group *group,
    const RIBBON_LinearPoint *point, float step, int force);
extern void PAR_DestroyGroup__FP9PAR_Group(struct PAR_Group *group);
extern void Lvl03Armor_DrawEyes__FP4Mobyf(Moby *self, float glow);

static __inline__ float Min(float a, float b)
{
    return a < b ? a : b;
}

static __inline__ void Copy3(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC4 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void TransformPoint(VEC3 *out, const MATRIX4 *m, const VEC3 *point)
{
    AddScaled(out, (const VEC3 *)&m->pos, &m->right, point->x);
    AddScaled(out, out, &m->up, point->y);
    AddScaled(out, out, &m->forward, point->z);
}

static __inline__ void Normalize(VEC3 *v)
{
    float len2;
    float inv;

    len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    if (len2 < 9.53674316e-07f) {
        return;
    }
    inv = 1.0f / sqrtf(len2);
    v->x = v->x * inv;
    v->y = v->y * inv;
    v->z = v->z * inv;
}

static __inline__ void Turn(Moby *self, MATRIX3 *rotation, float angle)
{
    VEC_ConstructRotAxisMat3__FP7MATRIX3PC4VEC3f(rotation, (const VEC3 *)&self->matrix.right, angle);
    VEC_MultiplyMatrix4By3__FP7MATRIX4PC7MATRIX4PC7MATRIX3(&self->matrix, &self->matrix, rotation);
}

void Lvl03Armor_Update__FP4Mobyf(Moby *self, float dt)
{
    struct PAR_Group *trail = self->state;
    MATRIX3 rotation;

    if (self->mode == 1) {
        RIBBON_LinearPoint point;
        float step = Min(self->time, 6.0f * 3.14159274f * (1.0f / 25.0f));

        Turn(self, &rotation, step);
        self->time -= step;
        Lvl03Armor_DrawEyes__FP4Mobyf(self, 1.0f - self->time * 0.545674086f);
        if (self->time <= 0.0f) {
            CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff((const VEC3 *)&self->matrix.pos, 30.0f, 30.0f, 100.0f, 8.0f,
                10.0f, 2.5f);
            self->mode = 2;
            self->phase = 0;
            self->time = 0.0f;
        }
        Copy3(&point.direction, &self->matrix.forward);
        AddScaled(&point.direction, &point.direction, &self->matrix.up, -0.5f);
        Normalize(&point.direction);
        TransformPoint(&point.pos, &self->matrix, &D_L07_00299C98);
        point.scale = 1.0f;
        point.unk_1C = 0.0f;
        RIBBON_MoveEndpoint__FP18RIBBON_LinearGroupPC18RIBBON_LinearPointfb(trail, &point, 0.01f, 0);
    } else if (self->mode == 2) {
        if (self->phase == 0) {
            Lvl03Armor_DrawEyes__FP4Mobyf(self, 1.0f);
            self->time += 1.0f / 25.0f;
            if (self->time >= 0.5f) {
                self->phase = 1;
                self->time = 1.83259583f;
            }
        } else {
            float step = Min(self->time, 0.5f * 3.14159274f * (1.0f / 25.0f));

            Turn(self, &rotation, -step);
            self->time -= step;
            Lvl03Armor_DrawEyes__FP4Mobyf(self, self->time * 0.545674086f);
            if (self->time <= 0.0f) {
                self->mode = 3;
                PAR_DestroyGroup__FP9PAR_Group(trail);
                self->flags |= 0x10;
            }
        }
    }
}
