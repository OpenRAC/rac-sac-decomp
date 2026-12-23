/* MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi -- 944 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the mesh of a gun moby moved by an offset, lit at that place. The
 * second function draws both guns of the player with their own field of view
 * and depth range, and restores the camera afterwards.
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

typedef union Color {
    unsigned char channel[4];
    unsigned int value;
} Color;

typedef struct ApeGeomDef ApeGeomDef;

typedef struct MobyForm {
    int unk_00;
    ApeGeomDef *geom;           /* 0x04 */
    char pad_08[0x34 - 0x8];
} MobyForm;

typedef struct MobyType {
    int unk_00;
    MobyForm *forms;            /* 0x04 */
} MobyType;

typedef struct Sub {
    char pad_00[0x18];
    unsigned short flags;       /* 0x18 */
} Sub;

typedef struct Moby {
    VEC4 right;                 /* 0x00 */
    VEC4 forward;               /* 0x10 */
    VEC4 up;                    /* 0x20 */
    VEC4 pos;                   /* 0x30 */
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    char pad_45[2];
    unsigned char field_47;     /* 0x47 */
    Sub *sub;                   /* 0x48 */
    char pad_4C[4];
    unsigned int *bones;        /* 0x50 */
    char pad_54[0x64 - 0x54];
    unsigned int flags;         /* 0x64 */
    Color ambientColor;         /* 0x68 */
    Color color;                /* 0x6C */
    char pad_70[0x78 - 0x70];
    unsigned char field_78;     /* 0x78 */
    unsigned char field_79;     /* 0x79 */
} Moby;

typedef struct PLAYER {
    char pad_00[0x3B4];
    Moby *gun;                  /* 0x3B4 */
    Moby *secondGun;            /* 0x3B8 */
    char pad_3BC[0x578 - 0x3BC];
    MATRIX4 gunMatrix;          /* 0x578 */
    char pad_5B8[0x6AC - 0x5B8];
    unsigned int unk_6AC_0 : 2; /* 0x6AC */
    unsigned int drawGuns : 1;
} PLAYER;

typedef struct UberBOG {
    unsigned int ambientColor;  /* 0x00 */
} UberBOG;

extern UberBOG *G_UberBOG;
extern unsigned int g_CurrentAmbientColor;
extern Color g_CurrentDynamicColor;
extern const VEC3 D_L01_002B89B8;
extern const VEC3 D_L01_002B89C8;

extern void LIGHT_SetAmbient__FUi(unsigned int color);
extern void LIGHT_SetupLightsNearPoint__FPC4VEC3(const VEC3 *point);
extern void SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff(ApeGeomDef *geom, unsigned int *bones,
    unsigned int a, unsigned int visibility, int b, int c, float d, float e);
extern int PLAYER_GetGunMeshGroupVisibility__FP6PLAYER(PLAYER *player);
extern void VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern float CAMERA_GetFov__Fv(void);
extern float CAMERA_GetNearDepth__Fv(void);
extern float CAMERA_GetFarDepth__Fv(void);
extern float CAMERA_GetDefaultFov__Fv(void);
extern void CAMERA_SetFov__Ff(float fov);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern void CAMERA_CommitToDisplay__Fv(void);
extern void DISPLAY_ResetMatrixRenderStates__Fv(void);

static __inline__ void Vec3Set(VEC4 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ unsigned char IsVisible(const Sub *sub)
{
    return !(unsigned char)(sub->flags & 1);
}

void MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi(const Moby *moby, const VEC3 *offset, float scale,
    int visibility)
{
    MATRIX4 matrix;
    unsigned int ambient;
    float blendA;
    float blendB;

    LIGHT_SetAmbient__FUi(G_UberBOG->ambientColor);
    Vec3Set(&matrix.row[0], moby->right.x, moby->right.y, moby->right.z);
    Vec3Set(&matrix.row[1], moby->forward.x, moby->forward.y, moby->forward.z);
    Vec3Set(&matrix.row[2], moby->up.x, moby->up.y, moby->up.z);
    Vec3Set(&matrix.row[3], moby->pos.x, moby->pos.y, moby->pos.z);
    matrix.row[3].x += offset->x;
    matrix.row[3].y += offset->y;
    matrix.row[3].z += offset->z;
    matrix.row[0].w = 0.0f;
    matrix.row[1].w = 0.0f;
    matrix.row[2].w = 0.0f;
    matrix.row[3].w = 1.0f;
    LIGHT_SetupLightsNearPoint__FPC4VEC3((const VEC3 *)&moby->pos);

    ambient = 0xFFFFFFFF;
    if (moby->flags & 0xC0)
        ambient = moby->ambientColor.value;
    g_CurrentAmbientColor = ambient;
    g_CurrentDynamicColor = moby->color;
    blendA = moby->field_78 * (1.0f / 256.0f);
    blendB = moby->field_79 * (1.0f / 256.0f);
    SKIN_DrawMesh__FP10ApeGeomDefPUiUiUibiff(moby->type->forms[moby->form].geom, moby->bones, 0, visibility, 1,
        moby->field_47, blendA, blendB);
    g_CurrentAmbientColor = 0xFFFFFFFF;
}

void func_L01_182EF8(void *unused, PLAYER *player)
{
    VEC3 offset;
    VEC3 secondOffset;
    Moby *gun;
    Moby *secondGun;
    int visibility;
    float fov;
    float nearDepth;
    float farDepth;

    visibility = PLAYER_GetGunMeshGroupVisibility__FP6PLAYER(player);
    gun = player->gun;
    secondGun = player->secondGun;
    if (gun != 0 && player->drawGuns && gun->sub != 0 && !(gun->sub->flags & 1)) {
        VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&offset, &player->gunMatrix,
            &D_L01_002B89B8);
        fov = CAMERA_GetFov__Fv();
        nearDepth = CAMERA_GetNearDepth__Fv();
        farDepth = CAMERA_GetFarDepth__Fv();
        CAMERA_SetFov__Ff(CAMERA_GetDefaultFov__Fv());
        CAMERA_SetNearFarDepth__Fff(0.05f, 10.0f);
        CAMERA_CommitToDisplay__Fv();
        DISPLAY_ResetMatrixRenderStates__Fv();
        MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi(gun, &offset, 1.0f, visibility);
        if (secondGun != 0 && player->drawGuns && IsVisible(secondGun->sub)) {
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&secondOffset, &player->gunMatrix,
                &D_L01_002B89C8);
            MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi(secondGun, &secondOffset, 1.0f, visibility);
        }
        MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi(gun, &offset, 1.0f, visibility);
        if (secondGun != 0 && player->drawGuns && IsVisible(secondGun->sub)) {
            VEC_MulMat4Vec3ZeroW__FP4VEC3PC7MATRIX4PC4VEC3(&secondOffset, &player->gunMatrix,
                &D_L01_002B89C8);
            MOBY_DrawGunMoby__FPC4MobyPC4VEC3fi(secondGun, &secondOffset, 1.0f, visibility);
        }
        CAMERA_SetFov__Ff(fov);
        CAMERA_SetNearFarDepth__Fff(nearDepth, farDepth);
        CAMERA_CommitToDisplay__Fv();
        DISPLAY_ResetMatrixRenderStates__Fv();
    }
}
