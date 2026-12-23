/* ArenaMolotovManager_ResetTrigger__FP7Trigger -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a trigger its default size and parks it far outside the level.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;

typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Trigger {
    int unk_00;                     /* 0x00 */
    MATRIX4 localToWorld;           /* 0x04 */
    MATRIX4 worldToLocal;           /* 0x44 */
} Trigger;

extern const VEC3 D_L03_002D05D0;
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void SetRow(VEC4 *row, float x, float y, float z, float w)
{
    row->x = x;
    row->y = y;
    row->z = z;
    row->w = w;
}

static __inline__ void Scale(VEC4 *out, const VEC4 *v, float s)
{
    out->x = s * v->x;
    out->y = s * v->y;
    out->z = s * v->z;
}

static __inline__ void Copy(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void SetTransform(Trigger *self, const MATRIX4 *m, const VEC3 *size)
{
    Scale(&self->localToWorld.row[0], &m->row[0], size->x);
    Scale(&self->localToWorld.row[1], &m->row[1], size->y);
    Scale(&self->localToWorld.row[2], &m->row[2], size->z);
    Copy(&self->localToWorld.row[3], &m->row[3]);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&self->worldToLocal, &self->localToWorld);
}

void ArenaMolotovManager_ResetTrigger__FP7Trigger(Trigger *self)
{
    MATRIX4 m;

    SetRow(&m.row[2], 1.0f, 0.0f, 0.0f, 0.0f);
    SetRow(&m.row[1], 0.0f, 1.0f, 0.0f, 0.0f);
    SetRow(&m.row[0], 0.0f, 0.0f, 1.0f, 0.0f);
    SetRow(&m.row[3], -1000.0f, -1000.0f, -1000.0f, 1.0f);
    SetTransform(self, &m, &D_L03_002D05D0);
}
