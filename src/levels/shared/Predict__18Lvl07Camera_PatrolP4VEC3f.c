/* Predict__18Lvl07Camera_PatrolP4VEC3f -- 444 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Predicts where the patrolling camera will be after some frames by running the
 * path update on copies of its matrix and of its patrol data. The pointer
 * to the patrol data is read a second time for the copy.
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
    VEC4 right;             /* 0x00 */
    VEC4 up;                /* 0x10 */
    VEC4 forward;           /* 0x20 */
    VEC4 pos;               /* 0x30 */
} MATRIX4;

typedef struct NavigateParams NavigateParams;

typedef struct CameraParams CameraParams;

typedef struct PatrolData {
    char pad_00[0x14];
    int state;              /* 0x14 */
    float timer;            /* 0x18 */
} PatrolData;

typedef struct Moby {
    MATRIX4 matrix;         /* 0x00 */
    char pad_40[0x14];
    CameraParams *params;   /* 0x54 */
} Moby;

typedef struct StateOwner {
    char pad_00[0xC];
    PatrolData *data;       /* 0x0C */
    Moby *moby;             /* 0x10 */
} StateOwner;

typedef struct Lvl07Camera_Patrol {
    int field_00;
    StateOwner *owner;      /* 0x04 */
    const void *vtbl;       /* 0x08 */
    const NavigateParams *navigate; /* 0x0C */
    unsigned char reverse;  /* 0x10 */
    char pad_11;
    unsigned char node;     /* 0x12 */
} Lvl07Camera_Patrol;

extern int Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb(
    const CameraParams *params, MATRIX4 *matrix, PatrolData *data, unsigned char *node,
    unsigned char *reverse, const NavigateParams *navigate, int damage);

static __inline__ void CopyPosition(VEC3 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void Predict__18Lvl07Camera_PatrolP4VEC3f(Lvl07Camera_Patrol *self, VEC3 *out, float frames)
{
    Moby *moby = self->owner->moby;
    PatrolData *current = self->owner->data;
    CameraParams *params = moby->params;

    CopyPosition(out, &moby->matrix.pos);
    if (current->state == 0) {
        PatrolData data = *self->owner->data;
        int count = (int)(frames + 0.5f);
        MATRIX4 matrix = moby->matrix;
        unsigned char node = self->node;
        unsigned char reverse = self->reverse;
        int i;

        for (i = 0; i <= count; i++) {
            if (Lvl07Camera_PatrolUpdatePath__FPC16Lvl07CameraPvarsP7MATRIX4P26Lvl07Camera_PatrolTempDataPUcPbPC14NavigateParamsb(
                    params, &matrix, &data, &node, &reverse, self->navigate, 0)) {
                break;
            }
            matrix.pos.y = moby->matrix.pos.y;
        }
        out->x = matrix.pos.x;
        out->z = matrix.pos.z;
    }
}
