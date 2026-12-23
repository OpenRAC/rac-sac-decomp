/* ClankVehicleHover_MoveSkybox__FP4Moby -- 104 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps every layer of the sky centred on the camera.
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

typedef struct Moby {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC3 pos;                       /* 0x30 */
    float unk_3C;                   /* 0x3C */
    void *type;                     /* 0x40 */
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
} Moby;

extern VEC4 g_cam_worldMat[4];
extern int LEVEL_GetSkyLayerCount__Fv(void);
extern void LEVEL_SetSkyPos__FUiPC4VEC3(unsigned int layer, const VEC3 *pos);

void ClankVehicleHover_MoveSkybox__FP4Moby(Moby *self)
{
    const VEC4 *camera = g_cam_worldMat;
    int count = LEVEL_GetSkyLayerCount__Fv();
    int i;

    for (i = 0; i < count; i++)
        LEVEL_SetSkyPos__FUiPC4VEC3(i, (const VEC3 *)&camera[3]);
}
