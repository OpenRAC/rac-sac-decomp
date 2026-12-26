/* ArenaMolotovCocktail_GrowTrigger__FP4Moby -- 240 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Widens the fire trigger of the molotov cocktail by one step along its three axes and refreshes its
 * inverse matrix. Returns 1 once the trigger has its full size.
 *
 * It uses the same helper as SetTrigger, with the matrix of the trigger itself, so the position is copied
 * onto itself and the compiler removes the copy. The retail code shows it only in the registers and the
 * order round the rows.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VEC4 { float x, y, z, w; } VEC4;
typedef struct MATRIX4 { VEC4 row[4]; } MATRIX4;

typedef struct Trigger {
    int unk_00;
    MATRIX4 matrix;                 /* 0x04 */
    MATRIX4 inverse;                /* 0x44 */
} Trigger;

typedef struct MolotovState {
    char pad_00[0x48];
    Trigger *trigger;               /* 0x48 */
} MolotovState;

typedef struct Moby {
    char pad_00[0x58];
    MolotovState *state;            /* 0x58 */
} Moby;

/* the growth of one step */
extern const VEC3 D_L03_002D04B8;

extern int VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(MATRIX4 *dst, const MATRIX4 *src);

static __inline__ void ScaleRow(VEC4 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ void CopyRow(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
    out->w = in->w;
}

/* Gives the trigger the axes and the position of a matrix, scaled by a size. */
static __inline__ void SetVolume(Trigger *trigger, const MATRIX4 *m, const VEC3 *size)
{
    ScaleRow(&trigger->matrix.row[0], &m->row[0], size->x);
    ScaleRow(&trigger->matrix.row[1], &m->row[1], size->y);
    ScaleRow(&trigger->matrix.row[2], &m->row[2], size->z);
    CopyRow(&trigger->matrix.row[3], &m->row[3]);
    VEC_InverseMat4__FP7MATRIX4PC7MATRIX4(&trigger->inverse, &trigger->matrix);
}

int ArenaMolotovCocktail_GrowTrigger__FP4Moby(Moby *moby)
{
    Trigger *trigger = moby->state->trigger;

    if (trigger->matrix.row[2].x < 3.0f * 0.85f && trigger->matrix.row[2].z < 3.0f * 0.85f) {
        SetVolume(trigger, &trigger->matrix, &D_L03_002D04B8);
        return 0;
    }
    return 1;
}
