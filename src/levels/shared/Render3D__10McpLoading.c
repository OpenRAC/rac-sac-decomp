/* Render3D__10McpLoading -- 1136 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the loading screen scene: a cube that turns on two axes while it slides from side to
 * side. The corners go through the rotation, camera, perspective and viewport matrices and each
 * face is sent as a strip of four coloured points.
 * The retail frame also holds the room of a rotation matrix for the third axis, which nothing
 * fills. The check of the packet before every face is ours: nothing reads its result and no
 * instruction is left of it, but without it the addresses in the loop are kept elsewhere.
 * The names of the static data are ours; the compiler orders some address loads by name.
 */

typedef unsigned long u64;
typedef int u128 __attribute__((mode(TI)));
typedef float FMatrix[4][4] __attribute__((aligned(16)));
typedef float FVector[4] __attribute__((aligned(16)));
typedef int IVector[4] __attribute__((aligned(16)));

typedef struct sceGifPacket {
    unsigned int *pCurrent;         /* 0x00 */
    unsigned int *pBase;            /* 0x04 */
    unsigned int *pDmaTag;          /* 0x08 */
    unsigned int *pGifTag;          /* 0x0C */
} sceGifPacket;

typedef union GifTag {
    u64 part[2];
    u128 all;
} GifTag;

typedef struct ApeRect {
    short left;                     /* 0x0 */
    short top;                      /* 0x2 */
    short right;                    /* 0x4 */
    short bottom;                   /* 0x6 */
} ApeRect __attribute__((aligned(16)));

typedef struct PlatformGlobals {
    char pad_000[0x3E4];
    struct sceDmaChan *gifChannel;  /* 0x3E4 */
} PlatformGlobals;

typedef struct McpLoading {
    int active;                     /* 0x000 */
    unsigned char field;            /* 0x004 */
    unsigned int width;             /* 0x008 */
    unsigned int height;            /* 0x00C */
    char pad_010[0x260];
    float fov;                      /* 0x270 */
    float aspect;                   /* 0x274 */
    float nearZ;                    /* 0x278 */
    float farZ;                     /* 0x27C */
} McpLoading;

extern PlatformGlobals gplatformGlobals;
extern unsigned char _10McpLoading$s_InInterupt;

/* Angles, sideways speed and place of the cube, then its shape. */
extern float cubeAngleX_L01_24D490;

extern float cubeAngleZ_L01_24D494;
extern float slideSpeed_L01_24D498;
extern float cubeX_L01_24D49C;
extern FVector cubeCorners_L01_24D4A0[8];
extern u64 cornerColors_L01_24D520[8];
extern unsigned char faces_L01_24D560[6][4];
extern void sceVu0UnitMatrix(FMatrix m);
extern void sceVu0RotMatrixX(FMatrix out, FMatrix in, float angle);
extern void sceVu0RotMatrixZ(FMatrix out, FMatrix in, float angle);
extern void sceVu0CameraMatrix(FMatrix m, FVector p, FVector zd, FVector yd);
extern void sceVu0InversMatrix(FMatrix out, FMatrix in);
extern void sceVu0MulMatrix(FMatrix out, FMatrix a, FMatrix b);
extern void CalcPerspMatrixFovRH__10McpLoadingPA3_fffff(McpLoading *self, FMatrix m, float fov, float aspect, float nearZ, float farZ);
extern void CalcViewportMtx__10McpLoadingPA3_fPC7ApeRectff(McpLoading *self, FMatrix m, const ApeRect *rect, float offsetX, float offsetY);
extern void _sceVu0RotTransPers__FPiPA3_fPf(int *out, FMatrix m, float *v);
extern void sceGifPkInit(sceGifPacket *packet, void *base);
extern void sceGifPkReset(sceGifPacket *packet);
extern void sceGifPkCnt(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern void sceGifPkOpenGifTag(sceGifPacket *packet, u128 tag);
extern void sceGifPkCloseGifTag(sceGifPacket *packet);
extern void sceGifPkAddGsData(sceGifPacket *packet, u64 data);
extern void sceGifPkEnd(sceGifPacket *packet, unsigned int opt1, unsigned int opt2, unsigned int flag);
extern unsigned int sceGifPkTerminate(sceGifPacket *packet);
extern int FlushCache(int mode);
extern int iFlushCache(int mode);
extern void sceDmaSend(struct sceDmaChan *channel, void *tag);
extern int sceGsSyncPath(int mode, int timeout);

void Render3D__10McpLoading(McpLoading *self)
{
    FMatrix unit;
    FMatrix rotateX;
    FMatrix rotateY;
    FMatrix world;
    FMatrix view;

    cubeAngleX_L01_24D490 += 0.01f;
    if (cubeAngleX_L01_24D490 >= 3.14159265f) {
        cubeAngleX_L01_24D490 -= 2.0f * 3.14159265f;
    }
    cubeAngleZ_L01_24D494 += 0.015f;
    if (cubeAngleZ_L01_24D494 >= 3.14159265f) {
        cubeAngleZ_L01_24D494 -= 2.0f * 3.14159265f;
    }
    cubeX_L01_24D49C += slideSpeed_L01_24D498;
    if (__builtin_fabs(cubeX_L01_24D49C) >= 3.0) {
        slideSpeed_L01_24D498 = -slideSpeed_L01_24D498;
    }

    sceVu0UnitMatrix(unit);
    sceVu0RotMatrixX(rotateX, unit, cubeAngleX_L01_24D490);
    sceVu0RotMatrixZ(world, rotateX, cubeAngleZ_L01_24D494);
    world[3][0] = cubeX_L01_24D49C;
    world[3][1] = 0.0f;
    world[3][2] = 5.0f;

    {
        FVector position = { 0.0f, 0.0f, 0.0f, 0.0f };
        FVector direction = { 0.0f, 0.0f, -1.0f, 0.0f };
        FVector up = { 0.0f, 1.0f, 0.0f, 0.0f };
        FMatrix projection;
        FMatrix viewProjection;
        FMatrix viewport;
        ApeRect rect;
        FMatrix toScreen;
        FMatrix worldToScreen;
        IVector point;
        sceGifPacket packet;
        char buffer[0x400] __attribute__((aligned(16)));
        GifTag tag;
        unsigned int i;
        unsigned int j;
        int ignored;

        sceVu0CameraMatrix(view, position, direction, up);
        sceVu0InversMatrix(view, view);
        CalcPerspMatrixFovRH__10McpLoadingPA3_fffff(self, projection, self->fov, self->aspect, self->nearZ, self->farZ);
        sceVu0MulMatrix(viewProjection, projection, view);
        rect.left = 0;
        rect.top = 0;
        rect.right = self->width;
        rect.bottom = self->height;
        CalcViewportMtx__10McpLoadingPA3_fPC7ApeRectff(self, viewport, &rect, 0.0f, 0.0f);
        sceVu0MulMatrix(toScreen, viewport, viewProjection);
        sceVu0MulMatrix(worldToScreen, toScreen, world);

        sceGifPkInit(&packet, buffer);
        sceGifPkReset(&packet);
        sceGifPkCnt(&packet, 0, 0, 0);
        tag.part[0] = (1L << 60) | 0x8000;
        tag.part[1] = 0x0E;
        sceGifPkOpenGifTag(&packet, tag.all);
        sceGifPkAddGsData(&packet, 1);
        sceGifPkAddGsData(&packet, 0x1A);
        sceGifPkAddGsData(&packet, 0x70000);
        sceGifPkAddGsData(&packet, 0x47);
        sceGifPkAddGsData(&packet, 0xC);
        sceGifPkAddGsData(&packet, 0x00);
        for (i = 0; i < 6; i++) {
            j = 0;
            ignored = packet.pCurrent == 0 || packet.pBase == 0;
            for (; j < 4; j++) {
                unsigned int index = faces_L01_24D560[i][j];

                sceGifPkAddGsData(&packet, cornerColors_L01_24D520[index]);
                sceGifPkAddGsData(&packet, 0x01);
                _sceVu0RotTransPers__FPiPA3_fPf(point, worldToScreen, cubeCorners_L01_24D4A0[index]);
                sceGifPkAddGsData(&packet, (long)point[0] | ((long)point[1] << 16) | ((long)point[2] << 32));
                if (j < 2) {
                    sceGifPkAddGsData(&packet, 0x0D);
                } else {
                    sceGifPkAddGsData(&packet, 0x05);
                }
            }
        }
        sceGifPkAddGsData(&packet, 0x70000);
        sceGifPkAddGsData(&packet, 0x47);
        sceGifPkCloseGifTag(&packet);
        sceGifPkEnd(&packet, 0, 0, 0);
        sceGifPkTerminate(&packet);

        if (_10McpLoading$s_InInterupt) {
            iFlushCache(0);
        } else {
            FlushCache(0);
        }
        sceDmaSend(gplatformGlobals.gifChannel, (void *)((unsigned int)packet.pBase & 0x0FFFFFFF));
        sceGsSyncPath(0, 0);
    }
}
