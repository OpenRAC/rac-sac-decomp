/* RATCHET_SetOnGround__FP7RATCHETb -- 652 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks the ground below Ratchet and puts him on it, or starts the state
 * that fits what was found: falling, sliding, hazard damage, water or wading.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct EasedValue {
    float value;        /* 0x00 */
    float target;       /* 0x04 */
    float speed;        /* 0x08 */
    float acceleration; /* 0x0C */
    float deceleration; /* 0x10 */
    float maxSpeed;     /* 0x14 */
} EasedValue;

typedef struct RATCHET {
    char pad_000[0x34];
    float height;             /* 0x034 */
    char pad_038[0xB0 - 0x38];
    float field_B0;           /* 0x0B0 */
    char pad_0B4[0x1D4 - 0xB4];
    EasedValue easedHeight;   /* 0x1D4 */
    char pad_1EC[0x2C0 - 0x1EC];
    float field_2C0;          /* 0x2C0 */
    char pad_2C4[0xAB4 - 0x2C4];
    short state;              /* 0xAB4 */
    short nextState;          /* 0xAB6 */
    char pad_AB8[0xAE0 - 0xAB8];
    float field_AE0;          /* 0xAE0 */
    char pad_AE4[0xAF4 - 0xAE4];
    VEC3 groundNormal;        /* 0xAF4 */
    float field_B00;          /* 0xB00 */
    char pad_B04[4];
    int field_B08;            /* 0xB08 */
} RATCHET;

extern float g_plr_line_coll_y_ofs;
extern float G_plr_wade_water_height;
extern int G_levelId;

extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    RATCHET *self, float *groundHeight, float radius, float yOffset,
    float *waterHeight, int *status, VEC3 *normal);
extern void RATCHET_SetInWaterState__FP7RATCHET(RATCHET *self);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
    int hazard, unsigned int level, int replay);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float damage, int type, int strength, const void *position,
    const void *direction, void *source, int force);
extern void RATCHET_Wade__FP7RATCHETf(RATCHET *self, float waterHeight);
extern void RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(RATCHET *self, const void *moves);
extern void GU_AccelDescelFrameCorrect__FPffT0fff(
    float *value, float target, float *speed, float acceleration,
    float deceleration, float maxSpeed);

static __inline__ int IsNear(float a, float b, float tolerance)
{
    return __builtin_fabsf(a - b) <= tolerance;
}

void RATCHET_SetOnGround__FP7RATCHETb(RATCHET *self, int updateWade)
{
    float groundHeight = 0.0f;
    float waterHeight = 0.0f;
    int status;
    int result;

    result = PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
        self, &groundHeight, 0.5f, g_plr_line_coll_y_ofs, &waterHeight, &status, &self->groundNormal);
    if (result == 1) {
        if (status == 2 && waterHeight > self->height) {
            RATCHET_SetInWaterState__FP7RATCHET(self);
            return;
        }
        self->nextState = 4;
        self->field_B08 = 2;
        self->field_AE0 = 8.0f;
    } else if (result == 5) {
        self->height = groundHeight;
        self->nextState = 0x2F;
        self->field_B0 = 0.0f;
        self->field_B00 = 0.08f;
        self->field_B08 = 2;
        self->field_AE0 = 8.0f;
        self->field_2C0 = 60.0f * (1.0f / 50.0f);
    } else if (result == 6) {
        unsigned char atRest = IsNear(self->height, self->easedHeight.target, 0.00001f);

        if (atRest) {
            if (self->state != 0x3A && self->nextState != 0x3A) {
                if (PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                        ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                            0, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                        3, 1, 0, 0, 0, 0) != 3) {
                    self->easedHeight.target = groundHeight;
                    GU_AccelDescelFrameCorrect__FPffT0fff(
                        &self->easedHeight.value, self->easedHeight.target, &self->easedHeight.speed,
                        self->easedHeight.acceleration, self->easedHeight.deceleration, self->easedHeight.maxSpeed);
                    self->height = self->easedHeight.value;
                }
            }
        }
    } else {
        self->easedHeight.target = groundHeight;
        if (status == 3) {
            self->nextState = 0x1D;
        } else if (status == 2) {
            if (waterHeight - self->easedHeight.target > G_plr_wade_water_height) {
                self->easedHeight.target = waterHeight;
                RATCHET_SetInWaterState__FP7RATCHET(self);
            } else if (waterHeight > self->easedHeight.target) {
                RATCHET_Wade__FP7RATCHETf(self, waterHeight);
                if (updateWade) {
                    RATCHET_UpdateWade__FP7RATCHETPC19PLAYER_GROUND_MOVES(self, 0);
                }
            }
        }
        GU_AccelDescelFrameCorrect__FPffT0fff(
            &self->easedHeight.value, self->easedHeight.target, &self->easedHeight.speed,
            self->easedHeight.acceleration, self->easedHeight.deceleration, self->easedHeight.maxSpeed);
        self->height = self->easedHeight.value;
    }
}
