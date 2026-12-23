/* WrenchShared_ThrowStart__FP12WrenchSharedP4MobyT1PC4VEC3 -- 572 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts a wrench throw: takes over the wrench's matrix, turns it to the
 * thrower's axes, derives the target point from the throw direction and plays
 * the throw sound.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
} Moby;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;           /* 0x00 */
    unsigned int word_04;           /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct WrenchShared {
    char pad_00[0x40];
    MATRIX4 matrix;                 /* 0x40 */
    int unk_80;                     /* 0x80 */
    int unk_84;                     /* 0x84 */
    VEC3 direction;                 /* 0x88 */
    char pad_94[4];
    VEC3 target;                    /* 0x98 */
    char pad_A4[0x1C];
    int throwSound;                 /* 0xC0 */
    char pad_C4[2];
    unsigned char unk_C6;           /* 0xC6 */
    unsigned char unk_C7;           /* 0xC7 */
    unsigned char unk_C8;           /* 0xC8 */
    unsigned char unk_C9;           /* 0xC9 */
} WrenchShared;

extern const VEC3 D_L03_002D9100;
extern SOUND_ASSET_HANDLE D_L03_003DC2C0;

extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);

static __inline__ void CopyMatrix(MATRIX4 *dst, const MATRIX4 *src)
{
    dst->row[2].x = src->row[2].x;
    dst->row[2].y = src->row[2].y;
    dst->row[2].z = src->row[2].z;
    dst->row[2].w = src->row[2].w;
    dst->row[0].x = src->row[0].x;
    dst->row[0].y = src->row[0].y;
    dst->row[0].z = src->row[0].z;
    dst->row[0].w = src->row[0].w;
    dst->row[1].x = src->row[1].x;
    dst->row[1].y = src->row[1].y;
    dst->row[1].z = src->row[1].z;
    dst->row[1].w = src->row[1].w;
    dst->row[3].x = src->row[3].x;
    dst->row[3].y = src->row[3].y;
    dst->row[3].z = src->row[3].z;
    dst->row[3].w = src->row[3].w;
}

static __inline__ void CopyVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

static __inline__ void NegateVec3(VEC3 *dst, const VEC3 *src)
{
    dst->x = -src->x;
    dst->y = -src->y;
    dst->z = -src->z;
}

static __inline__ void AddVec3(VEC3 *dst, const VEC3 *a, const VEC3 *b)
{
    dst->x = a->x + b->x;
    dst->y = a->y + b->y;
    dst->z = a->z + b->z;
}

static __inline__ void ScaleVec3(VEC3 *dst, const VEC3 *src, float scale)
{
    dst->x = src->x * scale;
    dst->y = src->y * scale;
    dst->z = src->z * scale;
}

void WrenchShared_ThrowStart__FP12WrenchSharedP4MobyT1PC4VEC3(WrenchShared *self, Moby *wrench, Moby *thrower, const VEC3 *direction)
{
    VEC3 offset;
    VEC3 start;

    self->unk_C6 = 0;
    self->unk_C9 = 0;
    self->unk_C8 = 0;
    self->unk_80 = 0;
    self->unk_84 = 0;

    CopyMatrix(&self->matrix, &wrench->matrix);
    CopyVec3(&self->direction, direction);
    NegateVec3((VEC3 *)&self->matrix.row[1], (const VEC3 *)&thrower->matrix.row[2]);
    CopyVec3((VEC3 *)&self->matrix.row[2], (const VEC3 *)&thrower->matrix.row[1]);
    CopyVec3((VEC3 *)&self->matrix.row[0], (const VEC3 *)&thrower->matrix.row[0]);

    CopyVec3(&offset, &D_L03_002D9100);
    AddVec3(&start, (const VEC3 *)&self->matrix.row[3], &offset);
    ScaleVec3(&self->target, &self->direction, 6.0f);
    AddVec3(&self->target, &self->target, &start);

    self->throwSound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(wrench, &D_L03_003DC2C0, 1.0f, 1.0f, 1, 1.0f, 0, 0);
}
