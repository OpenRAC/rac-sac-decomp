/* Arena4Camera_UpdateCameraBottom__FP4Mobyf -- 80 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the lower half of the camera to the position of the upper half,
 * then calls a function of its type on it.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x1C];
    void (*unk_1C)(Moby *self);     /* 0x1C */
} MobyType;

typedef struct CameraParams {
    char pad_00[0x34];
    Moby *bottom;                   /* 0x34 */
} CameraParams;

struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[4];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x10];
    CameraParams *params;           /* 0x54 */
};

static __inline__ void Copy(VEC3 *out, const VEC3 *a)
{
    out->x = a->x;
    out->y = a->y;
    out->z = a->z;
}

void Arena4Camera_UpdateCameraBottom__FP4Mobyf(Moby *self, float dt)
{
    CameraParams *params = self->params;

    Copy(&params->bottom->pos, &self->pos);
    params->bottom->type->unk_1C(params->bottom);
}
