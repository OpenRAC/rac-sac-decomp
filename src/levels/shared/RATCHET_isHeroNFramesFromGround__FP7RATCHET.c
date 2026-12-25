/* RATCHET_isHeroNFramesFromGround__FP7RATCHET -- 304 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the falling hero reaches the ground within twelve frames: his
 * height is stepped forward with gravity, up to the terminal fall speed, and
 * compared with the height of the ground below him.
 * The start height of the ray is written twice: copied, then raised.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct {
    VEC3 normal;                /* 0x00 */
    float pad_0C;
    void *moby;                 /* 0x10 */
    int type;                   /* 0x14 */
    int pad_18[2];
} CollSurfaceInfo;

typedef struct RATCHET {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0x74];
    float fallSpeed;            /* 0xB0 */
    char pad_B4[0xA18];
    float gravity;              /* 0xACC */
} RATCHET;

extern float g_plr_line_coll_y_ofs;
extern float D_L03_00302A44;

extern int MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(float *hitHeight, CollSurfaceInfo *info, const VEC3 *start, float endHeight, int mask, int flags);

static __inline__ void ClampMin(float *value, const float *limit)
{
    if (*value < *limit) {
        *value = *limit;
    }
}

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int RATCHET_isHeroNFramesFromGround__FP7RATCHET(RATCHET *self)
{
    VEC3 start;
    CollSurfaceInfo info;
    float hit;
    unsigned char onGround;
    float ground;
    float y;
    float speed;
    unsigned int i;

    Copy(&start, &self->pos);
    start.y += g_plr_line_coll_y_ofs;
    onGround = MOBYCOLL_CollideDownRayWithWorld__FPfP15CollSurfaceInfoPC4VEC3fii(&hit, &info, &start, start.y - D_L03_00302A44, 0x78, 0);
    if (onGround) {
        ground = start.y - hit;
    } else {
        ground = start.y - 100.0f;
    }
    y = self->pos.y;
    speed = self->fallSpeed;
    for (i = 0; (float)i < 12.0f; i++) {
        float terminal = -0.38f;

        speed += self->gravity;
        ClampMin(&speed, &terminal);
        y += speed;
    }
    return y <= ground;
}
