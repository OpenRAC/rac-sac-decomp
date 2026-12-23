/* CAMDRIVER_Reset__Fv -- 452 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Puts the camera driver in charge of the main camera and restarts it from the
 * current world matrix, or from the identity before the first camera update.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct MATRIX3 {
    VEC3 row[3];                    /* 0x00 */
} MATRIX3;

/* Bit flags of the driver, kept in one 8-byte word. */
typedef struct CameraDriverFlags {
    unsigned char unk_00 : 6;
    unsigned char unk_06 : 1;       /* bit 6 */
    unsigned char unk_07 : 1;
    unsigned char unk_08 : 5;
    unsigned char unk_13 : 1;       /* bit 13 */
    unsigned char unk_14 : 1;       /* bit 14 */
    unsigned char unk_15 : 1;       /* bit 15 */
    unsigned char unk_16 : 2;
    unsigned char unk_18 : 1;       /* bit 18 */
    unsigned char unk_19 : 2;
    unsigned char unk_21 : 1;       /* bit 21 */
    unsigned char unk_22 : 2;
    unsigned char pad_03[5];
} __attribute__((aligned(8))) CameraDriverFlags;

typedef struct CameraDriver {
    MATRIX4 world;                  /* 0x000 */
    CameraDriverFlags flags;        /* 0x040 */
    char pad_048[0xC];
    MATRIX3 basis;                  /* 0x054 */
    char pad_078[0x28];
    int unk_A0;                     /* 0x0A0 */
    char pad_0A4[0x10];
    int unk_B4;                     /* 0x0B4 */
    char pad_0B8[0x28];
    int unk_E0;                     /* 0x0E0 */
    char pad_0E4[0xA0];
    VEC3 unk_184;                   /* 0x184 */
    char pad_190[0x48];
    VEC3 facing;                    /* 0x1D8 */
    char pad_1E4[0xE4];
    int unk_2C8;                    /* 0x2C8 */
} CameraDriver;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42;          /* 0x42 */
} GlobalVars;

extern CameraDriver D_L01_002D5BA0;
extern GlobalVars *pGV;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const VEC3 G_ZeroVector;
extern const VEC3 G_AtVector;

extern void CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern void VEC_SetIdentity__FP7MATRIX3(MATRIX3 *m);
extern void func_L01_014350(void);
extern void func_L01_00B658(void);

/* The last camera matrix, or null before the first update. */
static __inline__ const MATRIX4 *GetCameraMatrix(void)
{
    return g_cam_HasBeenUpdated ? &g_cam_worldMat : 0;
}

static __inline__ unsigned char IsFlag21Set(const CameraDriver *driver)
{
    return driver->flags.unk_21;
}

static __inline__ void CopyVector(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

/* Faces the driver forward and stops its running adjustments. */
static __inline__ void ResetFrom(CameraDriver *driver, const MATRIX4 *world)
{
    if (world == 0)
        world = &g_identityMatrix;
    driver->world = *world;
    VEC_SetIdentity__FP7MATRIX3(&driver->basis);
    CopyVector(&driver->unk_184, &G_ZeroVector);
    CopyVector(&driver->facing, &G_AtVector);
    driver->unk_A0 = 0;
    driver->unk_B4 = 0;
    driver->unk_E0 = 0;
    driver->unk_2C8 = 5;
}

void CAMDRIVER_Reset__Fv(void)
{
    int on;

    CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(
        0, CAMDRIVER_UpdateCallback__FPfT014CameraSystemIDPv, 0);
    D_L01_002D5BA0.flags.unk_13 = 1;
    D_L01_002D5BA0.flags.unk_14 = 1;
    D_L01_002D5BA0.flags.unk_15 = 0;
    D_L01_002D5BA0.flags.unk_06 = 0;
    on = pGV->unk_42 != 0 && !IsFlag21Set(&D_L01_002D5BA0);
    D_L01_002D5BA0.flags.unk_18 = on;

    ResetFrom(&D_L01_002D5BA0, GetCameraMatrix());
    func_L01_014350();
    func_L01_00B658();
}
