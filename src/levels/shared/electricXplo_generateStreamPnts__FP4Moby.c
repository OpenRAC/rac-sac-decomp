/* electricXplo_generateStreamPnts__FP4Moby -- 1344 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the stream table of an electric explosion: three main directions
 * around the axis to the camera, 120 degrees apart with a small random
 * deviation, and three bent directions that follow each of them. Every
 * direction also gets a random length, the last one of a stream a longer one.
 * The retail code tests the camera flag twice, once to see whether there is a
 * camera matrix and once more to fetch it.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_1684E8.c.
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

typedef struct StreamTable {
    float length[18];       /* 0x00 */
    char pad_48[0x18];
    VEC3 dir[18];           /* 0x60 */
} StreamTable;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;               /* 0x30 */
    char pad_3C[0x18];
    StreamTable *params;    /* 0x54 */
} Moby;

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern MATRIX4 g_identityMatrix;

extern float sqrtf(float x);
extern int rand(void);
extern void VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(MATRIX4 *out, float x, float y, float z, float angle);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    if (g_cam_HasBeenUpdated)
        return &g_cam_worldMat;
    return 0;
}

static __inline__ float Vary(float base, float spread)
{
    return base + spread * ((float)rand() * 4.656612873077393e-10f);
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

static __inline__ void Normalize(VEC3 *v)
{
    float len = v->x * v->x + v->y * v->y + v->z * v->z;

    if (!(len < 9.5367432e-7f)) {
        float inv = 1.0f / sqrtf(len);

        v->x *= inv;
        v->y *= inv;
        v->z *= inv;
    }
}

void electricXplo_generateStreamPnts__FP4Moby(Moby *moby)
{
    MATRIX4 turn;
    VEC3 axis;
    VEC3 main;
    VEC3 tip;
    MATRIX4 *camera;
    StreamTable *table;
    float angle;
    float total;
    unsigned int i;
    unsigned int k;
    VEC3 *out;
    unsigned int j;

    if (GetCameraMatrix())
        camera = GetCameraMatrix();
    else
        camera = &g_identityMatrix;
    table = moby->params;
    Sub(&axis, (VEC3 *)&camera->row[3], &moby->pos);
    Normalize(&axis);
    Cross(&main, (VEC3 *)&camera->row[1], &axis);
    Normalize(&main);
    for (i = 0; i < 3; i++) {
        total = 0.0f;
        angle = Vary(-0.17453294f, 0.34906587f);
        VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&turn, axis.x, axis.y, axis.z, angle + 2.0943952f);
        VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&main, &turn, &main);
        Copy(&table->dir[i * 6], &main);
        table->length[i * 6] = Vary(0.3f, 0.3f);
        Copy(&tip, &main);
        for (j = 1; j < 4; j++) {
            out = &table->dir[i * 6 + j];
            if (j == 1)
                angle = Vary(-2.3561945f, 4.712389f);
            else
                angle = Vary(-1.0471976f, 2.0943952f);
            if ((total > 0.0f && angle > 0.0f) || (total < 0.0f && angle < 0.0f))
                angle = -angle;
            k = i * 6 + j;
            VEC_ConstructRotAxisMat4__FP7MATRIX4ffff(&turn, axis.x, axis.y, axis.z, angle);
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&tip, &turn, &tip);
            Copy(out, &tip);
            if (j < 3)
                table->length[k] = Vary(0.3f, 0.3f);
            else
                table->length[k] = Vary(0.4f, 0.4f);
            total += angle;
        }
    }
}
