/* func_L01_0B4AE8 -- 632 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * The static initialization routine of the HUD translation unit: sets up the default
 * rotation, the map texture signatures, the empty entry table, the signatures of the
 * HUD sounds and the pause screen stack.
 */

typedef unsigned int u32;

typedef struct Quat {
    float x, y, z, w;
} Quat;

/* A texture name signature and the level screen it stands for. */
typedef struct MapSignature {
    unsigned int signature;                 /* 0x00 */
    int id;                                 /* 0x04 */
} MapSignature;

typedef struct HudEntry {
    int value;                              /* 0x00 */
    unsigned int id;                        /* 0x04 */
} HudEntry;

typedef struct ScreenStack {
    int words[1];
} ScreenStack;

typedef struct PauseModeData {
    char pad_00[0x40];
    ScreenStack screens;                    /* 0x40 */
} PauseModeData;

extern Quat D_L01_00329E18;
extern MapSignature signatures[3];
extern HudEntry D_L01_00329E40[14];
extern unsigned int D_L01_00329EB0[14];
extern PauseModeData g_PauseModeData;

extern const char D_L01_002A1150[];
extern const char D_L01_002A1158[];
extern const char D_L01_002A1160[];
extern const char D_L01_002A1168[];
extern const char D_L01_002A1178[];
extern const char D_L01_002A1188[];
extern const char D_L01_002A1198[];
extern const char D_L01_002A11A8[];
extern const char D_L01_002A11B8[];
extern const char D_L01_002A11C8[];
extern const char D_L01_002A11D8[];
extern const char D_L01_002A11E8[];
extern const char D_L01_002A11F8[];
extern const char D_L01_002A1210[];
extern const char D_L01_002A1220[];
extern const char D_L01_002A1230[];
extern const char D_L01_002A1240[];

extern void *memset(void *dst, int value, u32 size);
extern unsigned int SIG_CalcCaseInsensitiveSignature__FPCc(const char *name);
extern ScreenStack *__t5Stack2Z18ePAUSEMODE_SCREENSUi8(ScreenStack *self);

static __inline__ void SetQuat(Quat *self, float x, float y, float z, float w)
{
    self->x = x;
    self->y = y;
    self->z = z;
    self->w = w;
}

static __inline__ void ConstructEntries(HudEntry *entry, int last)
{
    while (last != -1) {
        entry->value = 0;
        entry->id = 0xFFFFFFFF;
        entry++;
        last--;
    }
}

static __inline__ void ConstructPauseModeData(PauseModeData *self)
{
    __t5Stack2Z18ePAUSEMODE_SCREENSUi8(&self->screens);
}

void func_L01_0B4AE8(int initialize, int priority)
{
    if (priority == 0xFFFF && initialize) {
        MapSignature *map;
        unsigned int *sound;

        SetQuat(&D_L01_00329E18, 0.0f, 0.0f, 0.0f, 1.0f);

        map = signatures;
        *map = (MapSignature) { SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1150), 10 };
        map++;
        *map = (MapSignature) { SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1158), 11 };
        map++;
        *map = (MapSignature) { SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1160), 12 };

        ConstructEntries(D_L01_00329E40, 13);

        sound = D_L01_00329EB0;
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1168);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1178);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1188);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1198);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11A8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11B8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11C8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11D8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11E8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A11F8);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1210);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1220);
        *sound++ = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1230);
        *sound = SIG_CalcCaseInsensitiveSignature__FPCc(D_L01_002A1240);

        ConstructPauseModeData(&g_PauseModeData);
    }
}
