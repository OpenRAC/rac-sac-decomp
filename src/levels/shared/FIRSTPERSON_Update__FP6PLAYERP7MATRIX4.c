/* FIRSTPERSON_Update__FP6PLAYERP7MATRIX4 -- 364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Updates the first person view: places the eye above the player, updates the view and
 * its matrix, and pulls the near plane in when a wall is close to the camera.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct CollSurfaceInfo {
    char pad_00[0x20];
} CollSurfaceInfo;

typedef struct GadgetState {
    char pad_00[0x44];
    int unk_44;                     /* 0x44 */
} GadgetState;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x538];
    GadgetState *gadgets;           /* 0x574 */
    char pad_578[0x30];
    VEC3 cameraPos;                 /* 0x5A8 */
    char pad_5B4[0x50];
    VEC3 up;                        /* 0x604 */
    char pad_610[0xC];
    int viewMode;                   /* 0x61C */
    char pad_620[0x9C];
    VEC3 eyePos;                    /* 0x6BC */
    char pad_6C8[0x20];
    float nearDepth;                /* 0x6E8 */
    char pad_6EC[0x10];
    unsigned char unk_6FC;          /* 0x6FC */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern void func_L01_182628(PLAYER *self);
extern void func_L01_1827D8(PLAYER *self);
extern void func_L01_1826C0(PLAYER *self);
extern void func_L01_182BD8(PLAYER *self, MATRIX4 *matrix);
extern float CAMERA_GetFarDepth__Fv(void);
extern void CAMERA_SetNearFarDepth__Fff(float nearDepth, float farDepth);
extern int MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(VEC3 *p0, VEC3 *p1, VEC3 *p2, VEC3 *p3, float *depth, CollSurfaceInfo *surface, const VEC3 *centre, float radius, int a, int b, int c, unsigned int d, int e);

static __inline__ int IsGadgetMode(const PLAYER *player, int mode)
{
    return player->gadgets->unk_44 == mode;
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

void FIRSTPERSON_Update__FP6PLAYERP7MATRIX4(PLAYER *self, MATRIX4 *matrix)
{
    float height = 1.1f;

    if (IsGadgetMode(g_pActivePlayer, 1)) {
        height = 0.8f;
    }
    AddScaled(&self->eyePos, &self->pos, &self->up, height);
    func_L01_182628(self);
    func_L01_1827D8(self);
    func_L01_1826C0(self);
    func_L01_182BD8(self, matrix);
    if (self->viewMode == 1) {
        VEC3 p0, p1, p2, p3;
        CollSurfaceInfo surface;
        float depth;
        float farDepth = CAMERA_GetFarDepth__Fv();

        if (MOBYCOLL_IntersectSphereWithWorld__FP4VEC3N30PfP15CollSurfaceInfoPC4VEC3fiiiUib(&p0, &p1, &p2, &p3, &depth, &surface, &self->cameraPos, 1.0f, 0x28, 0, 0, 0, 1)) {
            CAMERA_SetNearFarDepth__Fff((self->nearDepth - 0.4f) * depth + 0.4f, farDepth);
        } else {
            CAMERA_SetNearFarDepth__Fff(self->nearDepth, farDepth);
        }
    }
    self->unk_6FC = 0;
}
