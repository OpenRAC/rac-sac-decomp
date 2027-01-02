/* BoltCrankCam_Update__FP4Mobyf -- 648 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the camera of a bolt crank: it waits until Ratchet turns the crank, blends
 * the camera to the given view while he does, and rests a while afterwards.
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
    VEC3 forward;                   /* 0x20 */
    char pad_2C[4];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct BoltCrankCamParams *params; /* 0x54 */
    char pad_58[0x18];
    float timer;                    /* 0x70 */
} Moby;

typedef struct BoltCrankCamParams {
    Moby *crank;                    /* 0x00 */
    float distance;                 /* 0x04 */
    float height;                   /* 0x08 */
    float lookUp;                   /* 0x0C */
    float elevation;                /* 0x10 */
    float azimuth;                  /* 0x14 */
    float blendTime;                /* 0x18 */
} BoltCrankCamParams;

extern Moby *RATCHET_GetBoltcrankingMoby__Fv(void);
extern int RATCHET_IsBoltcranking__Fv(void);
extern void CAMDRIVER_SetTargetFacing__FPC4VEC3(const VEC3 *facing);
extern void CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(const VEC3 *pos, int flag, float time, void *instance);
extern void PLAYER_SetUserCam__Fb(int on);
extern void CAMDRIVER_SetTargetJoyInputs__Fff(float x, float y);
extern void CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(float distance, int priority, float weight, int blend);
extern void CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(float height, int priority, float weight, int blend);
extern void CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(float azimuth, int priority, float weight, int blend);
extern void CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(float elevation, int priority, float weight, int blend);
extern void CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(float lookUp, int priority, float weight, int blend);
extern void CAMDRIVER_SetCollision__FbN20(int a, int b, int c);
extern void CAMDRIVER_EnableControl__Fb(int enable);

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void BoltCrankCam_Update__FP4Mobyf(Moby *self, float dt)
{
    BoltCrankCamParams *params = self->params;

    switch (self->mode) {
    case 1: {
        Moby *crank = RATCHET_GetBoltcrankingMoby__Fv();

        if (crank != 0 && params->crank == crank) {
            VEC3 pos;

            self->mode = 2;
            CAMDRIVER_SetTargetFacing__FPC4VEC3(&params->crank->forward);
            CopyVec3(&pos, &params->crank->pos);
            pos.y += 0.8f;
            CAMDRIVER_SetTargetPos__FPC4VEC3bfP15ApeGeomInstance(&pos, 0, 1.0f / 25.0f, 0);
            PLAYER_SetUserCam__Fb(1);
            params->blendTime = 1.0f;
        }
        break;
    }
    case 2: {
        float weight;

        CAMDRIVER_SetTargetJoyInputs__Fff(0.0f, 0.0f);
        weight = 1.0f;
        if (!(params->blendTime < 1.0f / 25.0f))
            weight = (1.0f / 25.0f) / params->blendTime;
        CAMDRIVER_SetDistance__Ffif16CamPropertyBlend(params->distance, 100, weight, 1);
        CAMDRIVER_SetHeight__Ffif16CamPropertyBlend(params->height - 0.8f, 100, weight, 1);
        CAMDRIVER_SetAzimuth__Ffif16CamPropertyBlend(params->azimuth, 100, weight, 1);
        CAMDRIVER_SetElevation__Ffif16CamPropertyBlend(params->elevation, 100, weight, 1);
        CAMDRIVER_SetTargetLookUp__Ffif16CamPropertyBlend(params->lookUp - 0.8f, 100, weight, 1);
        CAMDRIVER_SetCollision__FbN20(0, 1, 1);
        CAMDRIVER_EnableControl__Fb(0);
        PLAYER_SetUserCam__Fb(1);
        params->blendTime -= 1.0f / 25.0f;
        if (params->blendTime < 0.0f)
            params->blendTime = 0.0f;
        if (!RATCHET_IsBoltcranking__Fv()) {
            self->mode = 3;
            self->timer = 20.0f;
        }
        break;
    }
    case 3:
        CAMDRIVER_SetCollision__FbN20(0, 1, 1);
        CAMDRIVER_EnableControl__Fb(0);
        self->timer -= 1.0f;
        if (self->timer <= 0.0f)
            self->mode = 1;
        break;
    }
}
