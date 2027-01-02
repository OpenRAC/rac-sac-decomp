/* func_L01_014350 -- 884 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Puts the camera driver back to its default settings: the up vector, the
 * mode flags, the four eased values and the follow distances and speeds.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct GlobalVars {
    char pad_00[0x24];
    int field_24;                   /* 0x24 */
    char pad_28[0x1A];
    unsigned short field_42;        /* 0x42 */
} GlobalVars;

typedef struct Obj {
    float value;                    /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    int field_0C;                   /* 0x0C */
    int field_10;                   /* 0x10 */
} Obj;

typedef struct CameraDriver {
    char pad_000[0x40];
    unsigned char flag_0 : 1;       /* 0x040 */
    unsigned char flag_1 : 1;
    unsigned char flag_2 : 1;
    unsigned char flag_3 : 1;
    unsigned char flag_4 : 1;
    unsigned char flag_5 : 1;
    unsigned char flag_6 : 1;
    unsigned char flag_7 : 1;
    unsigned char flag_8 : 1;       /* 0x041 */
    unsigned char flag_9 : 1;
    unsigned char flag_10 : 1;
    unsigned char flag_11 : 1;
    unsigned char flag_12 : 1;
    unsigned char flag_13 : 1;
    unsigned char flag_14 : 1;
    unsigned char flag_15 : 1;
    unsigned char flag_16 : 1;      /* 0x042 */
    unsigned char flag_17 : 1;
    unsigned char flag_18 : 1;
    unsigned char flag_19 : 1;
    unsigned char flag_20 : 1;
    unsigned char flag_21 : 1;
    VEC3 up;                        /* 0x044 */
    char pad_050[0x28];
    Obj eased[4];                   /* 0x078 */
    int field_0C8;                  /* 0x0C8 */
    char pad_0CC[0x88];
    float field_154;                /* 0x154 */
    char pad_158[8];
    int field_160;                  /* 0x160 */
    float field_164;                /* 0x164 */
    float field_168;                /* 0x168 */
    char pad_16C[0x38];
    VEC3 field_1A4;                 /* 0x1A4 */
    char pad_1B0[0x34];
    Obj field_1E4;                  /* 0x1E4 */
    char pad_1F8[0x14];
    int field_20C;                  /* 0x20C */
    char pad_210[8];
    int field_218;                  /* 0x218 */
    char pad_21C[0x14];
    int field_230;                  /* 0x230 */
    char pad_234[0x58];
    float field_28C;                /* 0x28C */
    float field_290;                /* 0x290 */
    float field_294;                /* 0x294 */
    float field_298;                /* 0x298 */
    float field_29C;                /* 0x29C */
    float field_2A0;                /* 0x2A0 */
    float field_2A4;                /* 0x2A4 */
    char pad_2A8[8];
    float field_2B0;                /* 0x2B0 */
    float field_2B4;                /* 0x2B4 */
    float field_2B8;                /* 0x2B8 */
    float field_2BC;                /* 0x2BC */
    float field_2C0;                /* 0x2C0 */
    float field_2C4;                /* 0x2C4 */
    char pad_2C8[0x74];
    float field_33C;                /* 0x33C */
    float field_340;                /* 0x340 */
    float field_344;                /* 0x344 */
    float field_348;                /* 0x348 */
    float field_34C;                /* 0x34C */
    float field_350;                /* 0x350 */
} __attribute__((aligned(16))) CameraDriver;

extern const VEC3 G_UpVector;
extern const VEC3 G_ZeroVector;
typedef struct GlobalVarsHolder {
    GlobalVars *instance;
} GlobalVarsHolder;

extern GlobalVarsHolder pGV;
extern CameraDriver D_L01_002D5BA0;

extern void func_L01_00A8A0(Obj *o, float f0, float f1, int i0, int i1);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ unsigned char IsFlag18(const CameraDriver *driver)
{
    return driver->flag_18;
}

static __inline__ unsigned char IsFlag20(const CameraDriver *driver)
{
    return driver->flag_20;
}

static __inline__ unsigned char IsFlag21(const CameraDriver *driver)
{
    return driver->flag_21;
}

void func_L01_014350(void)
{
    Copy(&D_L01_002D5BA0.up, &G_UpVector);
    D_L01_002D5BA0.flag_0 = 1;
    D_L01_002D5BA0.flag_1 = 1;
    D_L01_002D5BA0.flag_2 = 1;
    D_L01_002D5BA0.flag_3 = !IsFlag20(&D_L01_002D5BA0) && pGV.instance->field_24 != 0;
    D_L01_002D5BA0.flag_10 = 1;
    D_L01_002D5BA0.flag_11 = 0;
    D_L01_002D5BA0.flag_12 = 0;
    D_L01_002D5BA0.flag_17 = 0;
    D_L01_002D5BA0.flag_9 = 0;
    D_L01_002D5BA0.flag_19 = IsFlag18(&D_L01_002D5BA0);
    D_L01_002D5BA0.flag_18 = pGV.instance->field_42 != 0 && !IsFlag21(&D_L01_002D5BA0);
    D_L01_002D5BA0.flag_20 = 0;
    D_L01_002D5BA0.flag_21 = 0;
    func_L01_00A8A0(&D_L01_002D5BA0.eased[0], 5.0f, 1.0f, 0, 2);
    func_L01_00A8A0(&D_L01_002D5BA0.eased[1], 1.14f, 1.0f, 0, 2);
    func_L01_00A8A0(&D_L01_002D5BA0.eased[2], D_L01_002D5BA0.eased[2].value, 1.0f, 0, 2);
    func_L01_00A8A0(&D_L01_002D5BA0.eased[3], D_L01_002D5BA0.eased[3].value, 1.0f, 0, 2);
    D_L01_002D5BA0.field_0C8 = 0;
    D_L01_002D5BA0.field_154 = 1.0f;
    D_L01_002D5BA0.field_160 = 0;
    D_L01_002D5BA0.field_164 = 1.0f;
    D_L01_002D5BA0.field_168 = 0.5f;
    Copy(&D_L01_002D5BA0.field_1A4, &G_ZeroVector);
    D_L01_002D5BA0.field_20C = 0;
    D_L01_002D5BA0.field_218 = 0;
    D_L01_002D5BA0.field_230 = 0;
    func_L01_00A8A0(&D_L01_002D5BA0.field_1E4, 0.4f, 1.0f, 0, 2);
    D_L01_002D5BA0.field_28C = 0.3f;
    D_L01_002D5BA0.field_290 = 0.85f;
    D_L01_002D5BA0.field_294 = 0.0f;
    D_L01_002D5BA0.field_298 = 0.0f;
    D_L01_002D5BA0.field_29C = -0.2f;
    D_L01_002D5BA0.field_2A0 = 0.5f;
    D_L01_002D5BA0.field_2A4 = 0.2f;
    D_L01_002D5BA0.field_2B0 = 1.03f;
    D_L01_002D5BA0.field_2B4 = pGV.instance->field_42 == 0 || IsFlag21(&D_L01_002D5BA0) ? 1.2f : 0.15f;
    D_L01_002D5BA0.field_2B8 = 0.9f;
    D_L01_002D5BA0.field_2BC = 1500.0f * (1.0f / 25.0f);
    D_L01_002D5BA0.field_2C0 = 0.7f;
    D_L01_002D5BA0.field_2C4 = 0.0f;
    D_L01_002D5BA0.field_33C = 0.0f;
    D_L01_002D5BA0.field_340 = 0.85f;
    D_L01_002D5BA0.field_344 = 0.2f;
    D_L01_002D5BA0.field_348 = 1.2f;
    D_L01_002D5BA0.field_34C = 1.0f;
    D_L01_002D5BA0.field_350 = 0.1f;
}
