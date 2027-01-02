/* FireLine_Spawn__FPC4VEC3T0RC18SOUND_ASSET_HANDLEi -- 828 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Creates a line of fire between two points: stretches the object's matrix from one
 * end to the other, stores its world bounds and inverse matrix, and starts its sound.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right; /* 0x00 */
    VEC4 up; /* 0x10 */
    VEC4 forward; /* 0x20 */
    VEC4 pos; /* 0x30 */
} MATRIX4;

typedef struct MATRIX43 {
    float m[12];
} MATRIX43;

typedef struct FireLineState {
    VEC3 field_00; /* 0x00 */
    VEC3 boundsMax; /* 0x0C */
    VEC3 boundsMin; /* 0x18 */
    MATRIX43 inverse; /* 0x24 */
    int sound; /* 0x54 */
    int field_58; /* 0x58 */
} FireLineState;

typedef struct Moby {
    MATRIX4 matrix; /* 0x00 */
    char pad_40[0x18];
    FireLineState *state; /* 0x58 */
    char pad_5C[0x14];
    float field_70; /* 0x70 */
} Moby;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern const VEC3 G_UpVector;
extern const VEC3 D_L03_002D1918;
extern const VEC3 D_L03_002D1928;

extern float sqrtf(float x);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *matrix, unsigned char flags);
extern void GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(VEC3 *min, VEC3 *max, const VEC3 *center, const VEC3 *extent, const VEC4 *right, const VEC4 *up, const VEC4 *forward);
extern void VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX418HintOrthogonalEnum(MATRIX43 *out, const MATRIX4 *in, int hint);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *moby, const SOUND_ASSET_HANDLE *sound, float volume, float pitch, int a, float distance, unsigned char b, int c);

static __inline__ void Subtract(VEC4 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(VEC4 *v, float scale)
{
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void Add(VEC4 *out, const VEC3 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ void AddTo(VEC3 *v, const VEC4 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

static __inline__ void Copy3(VEC4 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set3(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Cross(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float len2 = v->x * v->x + v->y * v->y + v->z * v->z;
    float scale;

    if (len2 < 9.5367431640625e-07f) {
        return;
    }
    scale = length / sqrtf(len2);
    v->x = v->x * scale;
    v->y = v->y * scale;
    v->z = v->z * scale;
}

void FireLine_Spawn__FPC4VEC3T0RC18SOUND_ASSET_HANDLEi(const VEC3 *start, const VEC3 *end, const SOUND_ASSET_HANDLE *sound, int value)
{
    Moby *moby = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x4CD3DC32, 0x4CD3DC32, 0, 0);

    if (moby != 0) {
        FireLineState *state = moby->state;
        VEC3 extent;
        VEC3 center;

        Subtract(&moby->matrix.right, end, start);
        Scale(&moby->matrix.right, 0.5f);
        Add(&moby->matrix.pos, start, &moby->matrix.right);
        Copy3(&moby->matrix.forward, &G_UpVector);
        Cross(&moby->matrix.up, &moby->matrix.right, &moby->matrix.forward);
        SetLength(&moby->matrix.up, 0.5f);
        Set3(&state->field_00, 0.0f, 0.0f, 0.0f);
        moby->field_70 = 125.0f;
        extent = D_L03_002D1918;
        center = D_L03_002D1928;
        GetAABBFromOBB__FP4VEC3T0PC4VEC3N42(&state->boundsMin, &state->boundsMax, &center, &extent, &moby->matrix.right, &moby->matrix.up, &moby->matrix.forward);
        AddTo(&state->boundsMin, &moby->matrix.pos);
        AddTo(&state->boundsMax, &moby->matrix.pos);
        VEC_InvertMat4x3__FP8MATRIX43PC7MATRIX418HintOrthogonalEnum(&state->inverse, &moby->matrix, 0);
        state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, sound, 1.0f, 1.0f, 1, 1.0f, 0, 0);
        state->field_58 = value;
    }
}
