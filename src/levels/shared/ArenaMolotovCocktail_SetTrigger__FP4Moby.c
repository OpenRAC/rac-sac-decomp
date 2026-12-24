/* ArenaMolotovCocktail_SetTrigger__FP4Moby -- 388 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places the fire trigger volume at the cocktail: an unrotated box of fixed
 * size, with its inverse matrix.
 *
 * As in the retail code, the position row of the copied identity matrix is
 * overwritten by the cocktail's position before it is read.
 */

typedef struct { float x, y, z; } VEC3;
typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct TriggerVolume {
    int unk_00;
    MATRIX4 matrix;                         /* 0x04 */
    MATRIX4 inverse;                        /* 0x44 */
} TriggerVolume;

typedef struct CocktailState {
    char pad_00[0x48];
    TriggerVolume *trigger;                 /* 0x48 */
} CocktailState;

typedef struct Moby {
    VEC4 row[3];                            /* 0x00 */
    VEC4 pos;                               /* 0x30 */
    char pad_40[0x18];
    CocktailState *state;                   /* 0x58 */
} Moby;

extern const MATRIX4 g_identityMatrix;
extern const VEC3 D_L03_002D04A8;
extern void VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *out, const MATRIX4 *in);

static __inline__ void SetMatrix(MATRIX4 *m, float zx, float zy, float zz, float zw,
                                 float xx, float xy, float xz, float xw,
                                 float yx, float yy, float yz, float yw,
                                 float px, float py, float pz, float pw)
{
    m->row[2].x = zx;
    m->row[2].y = zy;
    m->row[2].z = zz;
    m->row[2].w = zw;
    m->row[0].x = xx;
    m->row[0].y = xy;
    m->row[0].z = xz;
    m->row[0].w = xw;
    m->row[1].x = yx;
    m->row[1].y = yy;
    m->row[1].z = yz;
    m->row[1].w = yw;
    m->row[3].x = px;
    m->row[3].y = py;
    m->row[3].z = pz;
    m->row[3].w = pw;
}

static __inline__ void CopyMatrix(MATRIX4 *out, const MATRIX4 *in)
{
    SetMatrix(out, in->row[2].x, in->row[2].y, in->row[2].z, in->row[2].w,
              in->row[0].x, in->row[0].y, in->row[0].z, in->row[0].w,
              in->row[1].x, in->row[1].y, in->row[1].z, in->row[1].w,
              in->row[3].x, in->row[3].y, in->row[3].z, in->row[3].w);
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

static __inline__ void ScaleRow(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void SetVolume(TriggerVolume *trigger, const MATRIX4 *m, const VEC3 *size)
{
    ScaleRow(&trigger->matrix.row[0], &m->row[0], size->x);
    ScaleRow(&trigger->matrix.row[1], &m->row[1], size->y);
    ScaleRow(&trigger->matrix.row[2], &m->row[2], size->z);
    CopyRow(&trigger->matrix.row[3], &m->row[3]);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&trigger->inverse, &trigger->matrix);
}

void ArenaMolotovCocktail_SetTrigger__FP4Moby(Moby *self)
{
    MATRIX4 matrix;
    CocktailState *state;

    CopyMatrix(&matrix, &g_identityMatrix);
    state = self->state;
    CopyRow(&matrix.row[3], &self->pos);
    SetVolume(state->trigger, &matrix, &D_L03_002D04A8);
}
