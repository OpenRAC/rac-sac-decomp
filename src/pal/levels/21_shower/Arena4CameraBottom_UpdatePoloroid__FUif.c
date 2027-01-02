/* Arena4CameraBottom_UpdatePoloroid__FUif -- 512 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Spins and grows a snapshot in front of the game camera, with a faint copy at
 * the previous angle until the snapshot has reached full size.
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
    VEC4 row[4];
} MATRIX4;

#define PI 3.14159265f
#define TURNS_PER_SECOND(n) ((n) * 2.0f * PI * (1.0f / 50.0f))

extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern float D_L21_0028D180;
extern unsigned int D_L21_0028D184;
extern unsigned int D_L21_003D2868[];

extern void DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(const VEC3 *pos, unsigned int material, float width, float height, unsigned int color, float angle, int flags);

#define WRAP_ANGLE(angle, minimum, maximum) \
    { \
        float low = (minimum); \
        float high = (maximum); \
        if ((angle) < low) \
            (angle) = high - (low - (angle)); \
        else if ((angle) > high) \
            (angle) = low + ((angle) - high); \
    }

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

void Arena4CameraBottom_UpdatePoloroid__FUif(unsigned int index, float time)
{
    float size = time * 2.0f;
    float angle = D_L21_0028D180 + (size * TURNS_PER_SECOND(-2.0f) + TURNS_PER_SECOND(4.0f));
    MATRIX4 *camera;
    VEC3 pos;
    float aspect;

    WRAP_ANGLE(angle, -PI, PI)
    camera = GetCameraMatrix();
    Copy(&pos, (const VEC3 *)&camera->row[3]);
    AddScaled(&pos, &pos, (const VEC3 *)&camera->row[2], 2.0f);
    if (size > 1.0f) {
        size = 1.0f;
        angle = 2.0f * PI;
    } else {
        unsigned int faded = D_L21_0028D184 & 0x99FFFFFF;

        DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&pos, D_L21_003D2868[index], size * 0.5f, size * 0.5f, faded, D_L21_0028D180, 0);
    }
    D_L21_0028D180 = angle;
    aspect = index != 4 ? 0.81045f : 1.0f;
    DRAW_DeferDraw2DRotatedCard__FPC4VEC3UiffUifi(&pos, D_L21_003D2868[index], size * 0.5f * aspect, size * 0.5f, D_L21_0028D184, angle, 0);
}
