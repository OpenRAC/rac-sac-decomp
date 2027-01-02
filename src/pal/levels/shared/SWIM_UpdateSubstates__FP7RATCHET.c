/* SWIM_UpdateSubstates__FP7RATCHET -- 824 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the surface swimming substates: treading water, swimming with ripples and
 * wading out, and the dive that leads to the underwater state.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x48];
    char *mixer; /* 0x48 */
} Moby;

typedef struct Controls {
    char pad_00[0x18];
    unsigned int pressed; /* 0x18 */
} Controls;

typedef struct SpriteEmitParams {
    int unk_00;
} SpriteEmitParams;

typedef struct GlobalVars {
    char pad_00[0x42];
    unsigned short unk_42; /* 0x42 */
} GlobalVars;

typedef struct SPRING_F {
    float value;    /* 0x00 */
    float target;   /* 0x04 */
    float velocity; /* 0x08 */
    float accel;    /* 0x0C */
    float decel;    /* 0x10 */
    float maxSpeed; /* 0x14 */
} SPRING_F;

typedef struct RATCHET {
    char pad_000[0x30];
    VEC3 pos; /* 0x030 */
    char pad_03C[0x44];
    Controls controls; /* 0x080 */
    char pad_09C[0x14];
    float field_0B0; /* 0x0B0 */
    char pad_0B4[0x84];
    float moveTarget; /* 0x138 */
    char pad_13C[0x98];
    SPRING_F easedHeight; /* 0x1D4 */
    char pad_1EC[0x74];
    Moby *moby;                 /* 0x260 */
    unsigned int abilities0 : 8; /* 0x264 */
    unsigned int swimming : 1;
    unsigned int abilities9 : 23;
    char pad_268[0x54];
    float field_2BC; /* 0x2BC */
    char pad_2C0[0xFC];
    int anim; /* 0x3BC */
    char pad_3C0[0x6F6];
    unsigned short nextState; /* 0xAB6 */
    char pad_AB8[2];
    unsigned short substate; /* 0xABA */
    char pad_ABC[0x18];
    int field_AD4; /* 0xAD4 */
    int field_AD8; /* 0xAD8 */
    char pad_ADC[0x10];
    float field_AEC; /* 0xAEC */
    char pad_AF0[0x18];
    int field_B08; /* 0xB08 */
} __attribute__((aligned(16))) RATCHET;

extern GlobalVars *pGV;
extern unsigned int g_frameCount;
extern int D_L03_00296A88;
extern int D_L03_00296A8C;
extern const SpriteEmitParams D_L03_002D8CB0;
extern const SpriteEmitParams D_L03_002D8D00;
extern float G_plr_wade_water_height;

extern void SWIM_HandleCamera__FP7RATCHET(RATCHET *self);
extern void SWIM_UpdateControls_Analog__FP7RATCHET(RATCHET *self);
extern void GU_AccelDescel2__FPffT0fff(float *cur, float target, float *vel, float accel, float decel,
                                       float maxSpeed);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *m, unsigned int anim, float blend, int a, int b, float start);
extern void PLAYER_UpdateMovement__FP6PLAYER(RATCHET *self);
extern void SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(int system, const VEC3 *pos,
                                                                       const SpriteEmitParams *params, float a,
                                                                       float b);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(RATCHET *self, float *ground,
                                                                                float up, float down,
                                                                                float *water, int *status,
                                                                                VEC3 *normal);
extern int ANIM_IsBlending__FPC10ANIM_Mixer(char *mixer);
extern float MOBY_GetMobyAnimTime__FPC4Moby(const Moby *moby);

static __inline__ void SetSubstate(RATCHET *self, int substate, int anim, float blend)
{
    self->substate = substate;
    self->anim = anim;
    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, anim, blend, 0, 1, 0.0f);
}

void SWIM_UpdateSubstates__FP7RATCHET(RATCHET *self)
{
    Controls *controls = &self->controls;
    unsigned int pressed;

    self->swimming = 1;
    SWIM_HandleCamera__FP7RATCHET(self);
    pressed = controls->pressed;
    SWIM_UpdateControls_Analog__FP7RATCHET(self);
    GU_AccelDescel2__FPffT0fff(&self->easedHeight.value, self->easedHeight.target, &self->easedHeight.velocity,
                               0.01f, self->easedHeight.decel, self->easedHeight.maxSpeed);
    self->pos.y = self->easedHeight.value;
    if (((pressed & 0x80) || (pGV->unk_42 != 0 && (pressed & 0x100))) && self->field_2BC == 0.0f &&
        self->substate < 2) {
        SetSubstate(self, 2, 0x25, 0.2f);
    }
    if (self->substate == 0 && self->moveTarget != 0.0f) {
        SetSubstate(self, 1, 0x26, 0.3f);
    }
    if (self->substate == 1) {
        PLAYER_UpdateMovement__FP6PLAYER(self);
        SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00296A88, &self->pos, &D_L03_002D8CB0,
                                                                   0.52359879f, 1.04719758f);
        if (!(g_frameCount & 1)) {
            SparkSpriteNew_CircleSpawn__FiPC4VEC3PC16SpriteEmitParamsff(D_L03_00296A8C, &self->pos,
                                                                       &D_L03_002D8D00, 1.04719758f, 1.48352981f);
        }
        if (self->moveTarget == 0.0f) {
            SetSubstate(self, 0, 0x24, 0.4f);
        } else {
            float ground = 0.0f;
            float water = 0.0f;
            int status;
            int falling = PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
                self, &ground, 1000.0f, 2.0f, &water, &status, 0);

            if (status == 2) {
                self->easedHeight.target = water;
                if (!falling && water - ground < G_plr_wade_water_height) {
                    self->nextState = 0;
                }
            } else if (!falling) {
                self->nextState = 0;
            }
        }
    }
    if (self->substate == 2 && !ANIM_IsBlending__FPC10ANIM_Mixer(self->moby->mixer) &&
        MOBY_GetMobyAnimTime__FPC4Moby(self->moby) > 0.2f) {
        self->field_2BC = 240.0f * (1.0f / 50.0f);
        self->nextState = 0x1B;
        self->field_AEC = 1000.0f;
        self->field_B08 = 1;
        self->field_AD4 = 0;
        self->field_AD8 = 0;
        self->field_0B0 = 0.17f;
    }
}
