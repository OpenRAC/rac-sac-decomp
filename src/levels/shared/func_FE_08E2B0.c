/* func_FE_08E2B0 -- 544 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Static initialisation of the renderer's platform translation unit: the
 * platform globals, the device and the names of the shader parameters.
 */

typedef struct AglPs2VramBuf {
    unsigned int address;
    unsigned int width;
    unsigned int height;
    unsigned int bitsPerPixel;
    unsigned int bytesPerPixel;
    unsigned int size;
    unsigned int format;
} AglPs2VramBuf;

typedef struct PlatformGlobals {
    int unk_000[220];
    AglPs2VramBuf unk_370;
    AglPs2VramBuf unk_38C;
    AglPs2VramBuf unk_3A8;
    AglPs2VramBuf unk_3C4;
    int unk_3E0;
} PlatformGlobals;

typedef struct AgxDevice {
    int unk_00[36];
} AgxDevice;

extern void *memset(void *s, int c, unsigned int n);
extern void InvalidateCache__9AgxDevice(AgxDevice *self);
extern unsigned int GenerateHash32__7ApeHashPCc(const char *text);

extern PlatformGlobals gplatformGlobals;
extern AgxDevice g_agx;
extern unsigned int D_FE_00226A20;
extern const char D_FE_0012C5B8[];
extern unsigned int D_FE_00226A24;
extern const char D_FE_0012C5C0[];
extern unsigned int D_FE_00226A28;
extern const char D_FE_0012C5C8[];
extern unsigned int D_FE_00226A2C;
extern const char D_FE_0012C5D0[];
extern unsigned int D_FE_00226A30;
extern const char D_FE_0012C5D8[];
extern unsigned int D_FE_00226A34;
extern const char D_FE_0012C5E8[];
extern unsigned int D_FE_00226A38;
extern const char D_FE_0012C5F8[];
extern unsigned int D_FE_00226A3C;
extern const char D_FE_0012C608[];
extern unsigned int D_FE_00226A40;
extern const char D_FE_0012C618[];
extern unsigned int D_FE_00226A44;
extern const char D_FE_0012C628[];
extern unsigned int D_FE_00226A48;
extern const char D_FE_0012C638[];
extern unsigned int D_FE_00226A4C;
extern const char D_FE_0012C5B0[];
extern AglPs2VramBuf _14AglPostProcMgr$s_fxSurf[5];
extern AglPs2VramBuf D_FE_00226AE0;

static __inline__ void AglPs2VramBuf_Init(AglPs2VramBuf *self)
{
    self->address = 0;
    self->width = 0;
    self->height = 0;
    self->bitsPerPixel = 0;
    self->bytesPerPixel = 0;
    self->size = 0;
    self->format = 0;
}

static __inline__ void PlatformGlobals_Init(PlatformGlobals *self)
{
    AglPs2VramBuf_Init(&self->unk_370);
    AglPs2VramBuf_Init(&self->unk_38C);
    AglPs2VramBuf_Init(&self->unk_3A8);
    AglPs2VramBuf_Init(&self->unk_3C4);
    self->unk_3E0 = 0;
}

static __inline__ void AgxDevice_Init(AgxDevice *self)
{
    memset(self, 0, sizeof(AgxDevice));
    InvalidateCache__9AgxDevice(self);
}

void func_FE_08E2B0(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        PlatformGlobals_Init(&gplatformGlobals);
        AgxDevice_Init(&g_agx);
        D_FE_00226A20 = GenerateHash32__7ApeHashPCc(D_FE_0012C5B8);
        D_FE_00226A24 = GenerateHash32__7ApeHashPCc(D_FE_0012C5C0);
        D_FE_00226A28 = GenerateHash32__7ApeHashPCc(D_FE_0012C5C8);
        D_FE_00226A2C = GenerateHash32__7ApeHashPCc(D_FE_0012C5D0);
        D_FE_00226A30 = GenerateHash32__7ApeHashPCc(D_FE_0012C5D8);
        D_FE_00226A34 = GenerateHash32__7ApeHashPCc(D_FE_0012C5E8);
        D_FE_00226A38 = GenerateHash32__7ApeHashPCc(D_FE_0012C5F8);
        D_FE_00226A3C = GenerateHash32__7ApeHashPCc(D_FE_0012C608);
        D_FE_00226A40 = GenerateHash32__7ApeHashPCc(D_FE_0012C618);
        D_FE_00226A44 = GenerateHash32__7ApeHashPCc(D_FE_0012C628);
        D_FE_00226A48 = GenerateHash32__7ApeHashPCc(D_FE_0012C638);
        D_FE_00226A4C = GenerateHash32__7ApeHashPCc(D_FE_0012C5B0);
        {
            AglPs2VramBuf *element = _14AglPostProcMgr$s_fxSurf;
            int left = 4;
            do {
                AglPs2VramBuf_Init(element);
                element++;
                left--;
            } while (left != -1);
        }
        AglPs2VramBuf_Init(&D_FE_00226AE0);
    }
}
