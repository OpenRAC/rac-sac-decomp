/* Lvl07CameraBottom_GetCollisionPoint__FP4MobyP4VEC3PC4VEC3f -- 260 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Finds where something flying from a point at a given speed meets the camera: the time of
 * flight to the predicted position is refined ten times. A camera at rest is hit just below
 * its middle. As in the retail code, the height is stored before and after it is lowered.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC2 {
    float x, y;
} VEC2;

typedef struct CameraContent {
    char pad_00[8];
    struct Moby *cameraTop;         /* 0x08 */
} CameraContent;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0x12];
    CameraContent *state;           /* 0x58 */
} Moby;

extern float sqrtf(float x);
extern void Lvl07Camera_Predict__FP4MobyP4VEC3f(Moby *self, VEC3 *out, float time);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void SubtractXZ(VEC2 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->z - b->z;
}

static __inline__ float Length(const VEC2 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y);
}

void Lvl07CameraBottom_GetCollisionPoint__FP4MobyP4VEC3PC4VEC3f(Moby *self, VEC3 *out, const VEC3 *from, float speed)
{
    CameraContent *content = self->state;

    if (content->cameraTop->mode == 0) {
        Copy(out, &self->pos);
        out->y += -0.2f;
    } else {
        float time = 0.0f;
        int i;

        for (i = 0; i < 10; i++) {
            VEC2 delta;

            Lvl07Camera_Predict__FP4MobyP4VEC3f(content->cameraTop, out, time);
            SubtractXZ(&delta, out, from);
            time = Length(&delta) / speed;
        }
    }
}
