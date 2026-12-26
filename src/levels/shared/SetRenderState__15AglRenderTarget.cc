/* SetRenderState__15AglRenderTarget -- 1300 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Applies the render state of the target and uploads the clip matrices: the
 * view frustum planes, the guard-band planes turned into world space, and the
 * camera position with its flag word. The constructors of the plane and matrix
 * arrays do nothing: as in the retail code, their loops only count.
 */

typedef unsigned int u128 __attribute__((mode(TI), aligned(16)));
struct sceVif1Packet;

/* A point or a direction in one quadword. */
struct AVec3 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct AMtx {
    AVec3 row[4];
};

struct AVec4 {
    float x, y, z, w;

    AVec4() {}
    AVec4(const AVec3 &v) { *this = v; }

    AVec4 &operator=(const AVec3 &v);

    AVec4 &operator=(const AVec4 &v)
    {
        x = v.x;
        y = v.y;
        z = v.z;
        w = v.w;
        return *this;
    }

    void Set(float x, float y, float z, float w)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
} __attribute__((aligned(16)));

/* A plane: its normal and its distance. It can be read as the vector of its four numbers. */
struct APlane {
    AVec4 v;

    APlane() {}
    operator const AVec4 &() const { return v; }

    void Set(float x, float y, float z, float d) { v.Set(x, y, z, d); }
    APlane *Mul(const AMtx &m);
};

struct AMtx44 {
    AVec4 x, y, z, w;

    AMtx44() {}

    void Set(const AVec4 &x, const AVec4 &y, const AVec4 &z, const AVec4 &w)
    {
        this->x = x;
        this->y = y;
        this->z = z;
        this->w = w;
    }
    void *Transpose();
};

struct AglRenderTargetBase {
    char pad_00[0x30];
    unsigned char type;                 /* 0x30 */
    char pad_31[3];
    float fov;                          /* 0x34 */
    float nearZ;                        /* 0x38 */
    float farZ;                         /* 0x3C */
    char pad_40[4];
    unsigned short width;               /* 0x44 */
    char pad_46[0x3A];
    AVec4 frustum[6];                   /* 0x80 */
    char pad_E0[0x60];
    AMtx cameraToWorld;                 /* 0x140 */

    void SetRenderState();
};

struct AglRenderTarget : public AglRenderTargetBase {
};

struct AglRenderMgr {
    static AglRenderTarget *s_pRenderTarget;
};

#define VIF1_PACKET ((sceVif1Packet *)0x70000010)

extern "C" float D_FE_00225360;
extern "C" void sceVif1PkCnt(sceVif1Packet *packet, unsigned int option);
extern "C" void sceVif1PkAddCode(sceVif1Packet *packet, int code);
extern "C" void sceVif1PkOpenUpkCode(sceVif1Packet *packet, unsigned short address, unsigned int command,
                                     unsigned int cl, unsigned int wl);
extern "C" void sceVif1PkAddUpkData32N(sceVif1Packet *packet, const void *data, unsigned int count);
extern "C" void sceVif1PkAddUpkData128(sceVif1Packet *packet, u128 data);
extern "C" void sceVif1PkCloseUpkCode(sceVif1Packet *packet);
extern "C" float tanf(float angle);
extern "C" float atanf(float x);
extern "C" float cosf(float x);
extern "C" float sinf(float x);
extern void aglPs2VU0LoadClipPlanes(AMtx44 *planes);

/* Half of the angle under which a size is seen from a distance. */
static inline float HalfAngle(float halfSize, float distance)
{
    return atanf(halfSize / distance);
}

/* The fourth word of the position carries flags, not a number. */
static inline float FlagBits(int flags)
{
    union {
        int i;
        float f;
    } bits;

    bits.i = flags;
    return bits.f;
}

extern "C" void SetRenderState__15AglRenderTarget(AglRenderTarget *self)
{
    float half = 0.5f;
    float guard = 3192.0f;
    float width;
    float distance;
    float angleX;
    float angleY;
    float cosX;
    float sinX;
    float cosY;
    float sinY;

    self->AglRenderTargetBase::SetRenderState();
    sceVif1PkCnt(VIF1_PACKET, 0);
    sceVif1PkAddCode(VIF1_PACKET, 0x13000000);
    sceVif1PkAddCode(VIF1_PACKET, 0);
    sceVif1PkOpenUpkCode(VIF1_PACKET, 0x3DC, 0x6C, 4, 4);
    sceVif1PkAddUpkData32N(VIF1_PACKET, (void *)0x700000B0, 16);
    sceVif1PkAddUpkData32N(VIF1_PACKET, (void *)0x700000F0, 16);
    width = self->width;
    distance = width * half / tanf(self->fov * half);
    angleX = HalfAngle(D_FE_00225360 * half * guard, distance);
    cosX = cosf(angleX);
    sinX = sinf(angleX);
    angleY = HalfAngle(guard * half, distance);
    cosY = cosf(angleY);
    sinY = sinf(angleY);

    APlane plane[6];

    plane[0].Set(cosX, 0.0f, -sinX, 0.0f);
    plane[1].Set(-cosX, 0.0f, -sinX, 0.0f);
    plane[2].Set(0.0f, -cosY, -sinY, 0.0f);
    plane[3].Set(0.0f, cosY, -sinY, 0.0f);
    plane[4].Set(0.0f, 0.0f, -1.0f, -self->nearZ);
    plane[5].Set(0.0f, 0.0f, 1.0f, self->farZ);
    plane[0].Mul(self->cameraToWorld);
    plane[1].Mul(self->cameraToWorld);
    plane[2].Mul(self->cameraToWorld);
    plane[3].Mul(self->cameraToWorld);
    plane[4].Mul(self->cameraToWorld);
    plane[5].Mul(self->cameraToWorld);

    AMtx44 clip[3];

    clip[0].Set(self->frustum[0], self->frustum[1], self->frustum[2], self->frustum[3]);
    clip[1].Set(self->frustum[4], self->frustum[5], plane[4], plane[5]);
    clip[2].Set(plane[0], plane[1], plane[2], plane[3]);
    clip[0].Transpose();
    clip[1].Transpose();
    clip[2].Transpose();
    sceVif1PkAddUpkData32N(VIF1_PACKET, clip, 48);

    AVec4 position(self->cameraToWorld.row[3]);

    position.w = FlagBits(AglRenderMgr::s_pRenderTarget->type ? 0 : 0x8000);
    sceVif1PkAddUpkData128(VIF1_PACKET, *(u128 *)&position);
    sceVif1PkCloseUpkCode(VIF1_PACKET);
    aglPs2VU0LoadClipPlanes(clip);
}
