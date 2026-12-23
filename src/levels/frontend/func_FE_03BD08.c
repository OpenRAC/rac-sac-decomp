/* func_FE_03BD08 -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Constructs the static objects of the HUD: a rotation, the stack of pause screens, the
 * handles and names of the HUD sounds, and the map texture names with their identifiers.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct SOUND_ASSET_HANDLE {
    int bank;                               /* 0x00 */
    unsigned int index;                     /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct TextureSignature {
    unsigned int signature;                 /* 0x00 */
    int id;                                 /* 0x04 */
} TextureSignature;

typedef struct PauseModeData {
    char pad_00[0x40];
    int screens[10];                        /* 0x40 */
} PauseModeData;

extern VEC4 D_FE_001448D0;
extern PauseModeData g_PauseModeData;
extern SOUND_ASSET_HANDLE D_FE_00144960[14];
extern unsigned int D_FE_001449D0[14];
extern TextureSignature signatures[3];
extern const char D_FE_0011E878[];
extern const char D_FE_0011E888[];
extern const char D_FE_0011E898[];
extern const char D_FE_0011E8A8[];
extern const char D_FE_0011E8B8[];
extern const char D_FE_0011E8C8[];
extern const char D_FE_0011E8D8[];
extern const char D_FE_0011E8E8[];
extern const char D_FE_0011E8F8[];
extern const char D_FE_0011E908[];
extern const char D_FE_0011E920[];
extern const char D_FE_0011E930[];
extern const char D_FE_0011E940[];
extern const char D_FE_0011E950[];
extern const char D_FE_0011E968[];
extern const char D_FE_0011E970[];
extern const char D_FE_0011E978[];
extern void *__t5Stack2Z18ePAUSEMODE_SCREENSUi8(void *self);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern void *memset(void *dst, int value, unsigned int size);

static __inline__ void SetVec4(VEC4 *v, float x, float y, float z, float w)
{
    v->x = x;
    v->y = y;
    v->z = z;
    v->w = w;
}

static __inline__ PauseModeData *ConstructPauseModeData(PauseModeData *self)
{
    __t5Stack2Z18ePAUSEMODE_SCREENSUi8(self->screens);
    return self;
}

static __inline__ SOUND_ASSET_HANDLE *ConstructHandle(SOUND_ASSET_HANDLE *self)
{
    self->bank = 0;
    self->index = 0xFFFFFFFF;
    return self;
}

static __inline__ void ConstructHandles(SOUND_ASSET_HANDLE *handle, int last)
{
    while (last != -1) {
        ConstructHandle(handle);
        handle++;
        last--;
    }
}

void func_FE_03BD08(int construct, int priority)
{
    if (priority == 0xFFFF && construct) {
        unsigned int *sound;
        TextureSignature *texture;
        TextureSignature entry;

        SetVec4(&D_FE_001448D0, 0.0f, 0.0f, 0.0f, 1.0f);
        ConstructPauseModeData(&g_PauseModeData);
        ConstructHandles(D_FE_00144960, 13);
        sound = D_FE_001449D0;
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E878);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E888);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E898);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8A8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8B8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8C8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8D8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8E8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E8F8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E908);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E920);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E930);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E940);
        *sound = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E950);
        texture = signatures;
        memset(&entry, 0, sizeof(entry));
        entry.signature = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E968);
        entry.id = 10;
        *texture++ = entry;
        memset(&entry, 0, sizeof(entry));
        entry.signature = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E970);
        entry.id = 11;
        *texture++ = entry;
        memset(&entry, 0, sizeof(entry));
        entry.signature = SIG_CalcCaseInsensitiveSignature__FPCc(D_FE_0011E978);
        entry.id = 12;
        *texture = entry;
    }
}
