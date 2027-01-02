/* DancePlantEvent_Update__FP4Mobyf -- 956 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the plant event of the Countess dance: the camera waits at the plant, then follows the dance
 * during the button sequence. When the sequence is over the plant attacks the player or the
 * Countess, and the event ends together with its controller.
 * The player and the Countess are looked up at the start, and nothing reads either: of the
 * first the retail code keeps half of the address in a saved register, of the second the call.
 * It also tests twice that the last step has not begun yet.
 */

typedef unsigned int u32;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 left;                              /* 0x00 */
    VEC4 up;                                /* 0x10 */
    VEC4 forward;                           /* 0x20 */
    VEC4 pos;                               /* 0x30 */
} MATRIX4;

typedef struct MobyForm {
    int f00;                                /* 0x00 */
    int hasBounds;                          /* 0x04 */
    int f08;                                /* 0x08 */
    int solidMesh;                          /* 0x0C */
    int blocksPlayer;                       /* 0x10 */
    int blocksCamera;                       /* 0x14 */
    struct MobyModel *model;                /* 0x18 */
    char pad_1C[4];
    u32 animLibrary;                        /* 0x20 */
    char pad_24[0x10];
} MobyForm;

struct Moby;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                        /* 0x04 */
    char pad_08[8];
    int numMobies;                          /* 0x10 */
    char pad_14[0xC];
    struct Moby *mobies;                    /* 0x20 */
    char pad_24[0xC];
    u32 id;                                 /* 0x30 */
    char pad_34[0x14];
    unsigned char numForms;                 /* 0x48 */
    char pad_49[2];
    unsigned char category;                 /* 0x4B */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    MobyType *type;                         /* 0x40 */
    unsigned char form;                     /* 0x44 */
    unsigned char mode;                     /* 0x45 */
    unsigned char phase;                    /* 0x46 */
    unsigned char b47;                      /* 0x47 */
    struct AnimPose *pose;                  /* 0x48 */
    void *object;                           /* 0x4C */
    char pad_50[4];
    void *params;                           /* 0x54 */
    void *state;                            /* 0x58 */
    u32 door;                               /* 0x5C */
    char pad_60[4];
    u32 flags;                              /* 0x64 */
    char pad_68[4];
    u32 color;                              /* 0x6C */
    float timer;                            /* 0x70 */
    unsigned short drawFlags;               /* 0x74 */
    unsigned char drawDistance;             /* 0x76 */
    unsigned char updateDistance;           /* 0x77 */
    unsigned int classFlags;                /* 0x78: the top byte is the draw group */
} Moby;

typedef struct DancePlantLinks {
    Moby *previous;                         /* 0x00 */
    Moby *controller;                       /* 0x04 */
    Moby *plant;                            /* 0x08 */
    const MATRIX4 *camera;                  /* 0x0C */
} DancePlantLinks;

typedef struct AnimPose {
    char pad_00[0x10];
    float speed;                            /* 0x10 */
} AnimPose;

typedef struct PLAYER {
    char pad_0000[0x11F4];
    unsigned char dripping;                 /* 0x11F4 */
} PLAYER;

extern PLAYER *g_pActivePlayer;
extern const int D_L07_00299008[];
extern const char D_L07_00297B90[];
extern Moby *Countess_GetInstance__Fv(void);
extern void Countess_SetMat__FP7MATRIX4i(Moby *moby, int index);
extern void Countess_TurnOnSaliva__Fv(void);
extern int Lvl03DanceController_CanActivate__FP4MobyT0(Moby *moby, Moby *other);
extern int Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(Moby *moby, const void *info, const void *input, unsigned char index);
extern void Lvl03DanceController_BeginAnimeWoosh__Fv(void);
extern void Lvl03DanceController_StopAnimeWoosh__Fv(void);
extern int TimedButtonController_DidPlayerSucceed__FP4Moby(Moby *moby);
extern void Lvl03Plant_Activate__FP4Mobyb(Moby *moby, int attackPlayer);
extern void AnimeWoosh_SetMoveStyle__F19AnimeWooshMoveStyle(int style);
extern void DanceGuest_Clap__Fv(void);
extern void DancePlantEvent_SetCamera__FP4Moby(Moby *moby);
extern void DancePlantEvent_PlayerPostAnimOverride__FP4Moby(Moby *moby);
extern void DanceRose_SetExtraClankPostAnimCallback__FPFP4Moby_v(void *callback);
extern void CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv(void);
extern void CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(int id, void *fn, void *arg);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ void CopyAxes(MATRIX4 *out, const MATRIX4 *m)
{
    out->forward.x = m->forward.x;
    out->forward.y = m->forward.y;
    out->forward.z = m->forward.z;
    out->forward.w = m->forward.w;
    out->left.x = m->left.x;
    out->left.y = m->left.y;
    out->left.z = m->left.z;
    out->left.w = m->left.w;
    out->up.x = m->up.x;
    out->up.y = m->up.y;
    out->up.z = m->up.z;
    out->up.w = m->up.w;
    out->pos.x = m->pos.x;
    out->pos.y = m->pos.y;
    out->pos.z = m->pos.z;
    out->pos.w = m->pos.w;
}

static __inline__ int IsControllerDone(const Moby *moby)
{
    return moby->mode == 5;
}

static __inline__ int IsControllerStopped(const Moby *moby)
{
    return moby->mode == 6;
}

void DancePlantEvent_Update__FP4Mobyf(Moby *self, float dt)
{
    DancePlantLinks *links = self->params;
    MATRIX4 *camera = self->state;
    Moby *controller = links->controller;
    PLAYER *player = g_pActivePlayer;
    Moby *countess = Countess_GetInstance__Fv();

    switch (self->mode) {
    case 0:
        if (Lvl03DanceController_CanActivate__FP4MobyT0(controller, links->previous)
            && Lvl03DanceController_SwitchController__FP4MobyPC32TimedButtonControllerSectionInfoPC12SectionInputUc(controller, D_L07_00299008, D_L07_00297B90, 1)) {
            Countess_SetMat__FP7MATRIX4i(controller, D_L07_00299008[0] - 0x4F);
            CopyAxes(camera, links->camera);
            CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, camera);
            AnimeWoosh_SetMoveStyle__F19AnimeWooshMoveStyle(2);
            self->mode = 2;
            self->phase = 0;
            self->timer = 0.0f;
        }
        break;
    case 2:
        if (self->phase == 0) {
            self->timer += 1.0f / 25.0f;
            if (self->timer >= 4.0f) {
                DancePlantEvent_SetCamera__FP4Moby(self);
                self->timer = 0.0f;
                self->phase = 1;
            }
        } else {
            if (self->phase == 1) {
                self->timer += 1.0f / 25.0f;
                if (self->timer >= 4.0f) {
                    Lvl03DanceController_BeginAnimeWoosh__Fv();
                    self->phase = 2;
                }
            }
            DancePlantEvent_SetCamera__FP4Moby(self);
            if (IsControllerDone(controller)) {
                if (TimedButtonController_DidPlayerSucceed__FP4Moby(controller) == 1) {
                    self->mode = 4;
                    Lvl03Plant_Activate__FP4Mobyb(links->plant, 0);
                    links->plant->pose->speed = 0.8f;
                    self->phase = 0;
                } else {
                    self->mode = 3;
                    Lvl03Plant_Activate__FP4Mobyb(links->plant, 1);
                    self->phase = 0;
                }
                CAMERA_SetSystemUpdate__F14CameraSystemIDPFPfPf14CameraSystemIDPv_P7MATRIX4Pv(0, CAMERA_ReturnMatrixUpdateCallback__FPfT014CameraSystemIDPv, self);
                Lvl03DanceController_StopAnimeWoosh__Fv();
                DanceGuest_Clap__Fv();
            }
        }
        break;
    case 3:
        if (self->phase == 0 && MOBY_GetMobyAnimTime__FPC4Moby(links->plant) >= 14.0f / 15.0f) {
            Countess_TurnOnSaliva__Fv();
            self->phase++;
        }
        if (IsControllerStopped(controller))
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        break;
    case 4:
        if (self->phase == 0 && MOBY_GetMobyAnimTime__FPC4Moby(links->plant) >= 14.0f / 15.0f) {
            if (self->phase == 0)
                DanceRose_SetExtraClankPostAnimCallback__FPFP4Moby_v(DancePlantEvent_PlayerPostAnimOverride__FP4Moby);
            g_pActivePlayer->dripping = 1;
        }
        if (IsControllerStopped(controller)) {
            DanceRose_SetExtraClankPostAnimCallback__FPFP4Moby_v(0);
            g_pActivePlayer->dripping = 0;
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        }
        break;
    }
}
