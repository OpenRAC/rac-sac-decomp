/* GadgetBotRappel_Update__FP4Mobyf -- 1080 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the rappelling gadget bot: each mode starts its sound and animation
 * once, then moves the bot along the rope, down to the floor or off the wall.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct SOUND_ASSET_HANDLE {
    unsigned int word_00;
    unsigned int word_04;
} SOUND_ASSET_HANDLE;

typedef struct Moby {
    char pad_00[0x20];
    VEC3 up;                /* 0x20 */
    char pad_2C[4];
    VEC3 pos;               /* 0x30 */
    char pad_3C[9];
    unsigned char mode;     /* 0x45 */
    unsigned char phase;    /* 0x46 */
    char pad_47[0x11];
    void *state;            /* 0x58 */
} Moby;

struct RopeObject;

typedef struct RopeVtable {
    char pad_00[0x20];
    short delta;            /* 0x20 */
    short index;
    int (*release)(void *self, Moby *moby); /* 0x24 */
} RopeVtable;

typedef struct RopeObject {
    char pad_00[8];
    RopeVtable *vtable;     /* 0x08 */
} RopeObject;

typedef struct RappelState {
    float climbSpeed;       /* 0x00 */
    float dropSpeed;        /* 0x04 */
    int field_08;           /* 0x08 */
    RopeObject *rope;       /* 0x0C */
    char pad_10[4];
    unsigned int sound;     /* 0x14 */
} RappelState;

extern SOUND_ASSET_HANDLE D_L01_003ACE68;
extern SOUND_ASSET_HANDLE D_L01_003ACE70;

extern void MOBY_StopSound__FUi(unsigned int handle);
extern int MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(Moby *m, const SOUND_ASSET_HANDLE *h, float vol, float pitch, int b, float dist, unsigned char c, int d);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern int MOBY_CheckMobyAnimDone__FPC4Mobyb(const Moby *moby, int check_loop);
extern int GU_ClampToFloor__FP4VEC3fPfb(VEC3 *position, float height, float *floor, int snap);

static __inline__ void AddScaled(VEC3 *p, const VEC3 *dir, float scale)
{
    p->x += dir->x * scale;
    p->y += dir->y * scale;
    p->z += dir->z * scale;
}

static __inline__ void Release(RopeObject *rope, Moby *moby)
{
    rope->vtable->release((char *)rope + rope->vtable->delta, moby);
}

void GadgetBotRappel_Update__FP4Mobyf(Moby *moby, float dt)
{
    RappelState *state = (RappelState *)moby->state;
    unsigned char onFloor;

    switch (moby->mode) {
    case 0:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 30, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        moby->pos.y -= state->dropSpeed;
        break;
    case 1:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE70, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 32, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        moby->pos.y += state->climbSpeed;
        break;
    case 2:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 31, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        moby->pos.y -= state->dropSpeed * 2.0f;
        if (MOBY_CheckMobyAnimDone__FPC4Mobyb(moby, 1)) {
            moby->mode = 0;
            moby->phase = 0;
        }
        break;
    case 3:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            if (state->field_08 == 0 && state->rope != 0) {
                Release(state->rope, moby);
            }
            onFloor = GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            if (onFloor) {
                moby->phase = 2;
            } else {
                MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 9, 0.125f, 0, 1, 0.0f);
                moby->phase = 1;
            }
        } else if (moby->phase == 1) {
            onFloor = GU_ClampToFloor__FP4VEC3fPfb(&moby->pos, 0.2f, 0, 1);
            if (onFloor) {
                moby->phase = 2;
            } else {
                moby->pos.y -= 6.0f * (1.0f / 50.0f);
            }
        } else if (moby->phase == 2) {
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 11, 0.125f, 0, 1, 0.0f);
            moby->phase = 3;
        }
        break;
    case 4:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 6, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        AddScaled(&moby->pos, &moby->up, 10.0f * (1.0f / 50.0f));
        break;
    case 5:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            state->sound = MOBY_PlaySound__FP4MobyRC18SOUND_ASSET_HANDLEffbfUcT4(moby, &D_L01_003ACE68, 1.0f, 1.0f, 1, 1.0f, 0, 0);
            MOBY_BlendMobyAnimRandStart__FP4MobyUifbT3f(moby, 30, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        moby->pos.y -= 0.5f * (1.0f / 50.0f);
        break;
    case 6:
        if (moby->phase == 0) {
            MOBY_StopSound__FUi(state->sound);
            MOBY_BlendMobyAnim__FP4MobyUifbT3f(moby, 24, 0.125f, 0, 1, 0.0f);
            moby->phase = 1;
        }
        break;
    }
}
