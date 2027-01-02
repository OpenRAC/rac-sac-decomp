/* RATCHET_JumpFallCheckLanding__FP7RATCHET -- 1344 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks whether the falling Ratchet has reached the ground or water and, if
 * so, puts him down, handles hazards and wading and picks the landing state.
 * Returns 1 once he has landed. The result of the hazard damage is not used,
 * and seven of the jump states are tested a second time to tell them from
 * state 4. The depth of the water is compared with the wading depth a second
 * time after the landing, although nothing has changed it since the first test.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Moby {
    char pad_00[0x64];
    unsigned int flags;         /* 0x64 */
} Moby;

typedef struct EasedValue {
    float value;                /* 0x00 */
    float target;               /* 0x04 */
    float speed;                /* 0x08 */
} EasedValue;

typedef struct RATCHET {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[0xB0 - 0x3C];
    float fallSpeed;            /* 0xB0 */
    char pad_B4[0x1D4 - 0xB4];
    EasedValue easedHeight;     /* 0x1D4 */
    char pad_1E0[0x260 - 0x1E0];
    Moby *moby;                 /* 0x260 */
    char pad_264[0x2C0 - 0x264];
    float unk_2C0;              /* 0x2C0 */
    char pad_2C4[0x344 - 0x2C4];
    int weaponId;               /* 0x344 */
    char pad_348[0x358 - 0x348];
    unsigned int previousWeapon; /* 0x358 */
    char pad_35C[0x3BC - 0x35C];
    int anim;                   /* 0x3BC */
    char pad_3C0[0xAB4 - 0x3C0];
    short state;                /* 0xAB4 */
    short nextState;            /* 0xAB6 */
    char pad_AB8[0xAF0 - 0xAB8];
    float landTime;             /* 0xAF0 */
    VEC3 slideDirection;        /* 0xAF4 */
    float slideSpeed;           /* 0xB00 */
    char pad_B04[0xB08 - 0xB04];
    int jumpPhase;              /* 0xB08 */
    char pad_B0C[0xB94 - 0xB0C];
    Moby *helipack;             /* 0xB94 */
} RATCHET;

extern float g_plr_line_coll_y_ofs;
extern float G_plr_wade_water_height;
extern int G_levelId;

extern float sqrtf(float x);
extern int PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
    RATCHET *player, float *groundY, float above, float below, float *waterY,
    int *status, VEC3 *normal);
extern void RATCHET_SetInWaterState__FP7RATCHET(RATCHET *self);
extern void RATCHET_Wade__FP7RATCHETf(RATCHET *self, float waterY);
extern void MOBY_BlendMobyAnim__FP4MobyUifbT3f(Moby *moby, unsigned int anim, float blend, int a, int loop, float start);
extern void Helipack_Contract__FP4Moby(Moby *moby);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern float ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(int hazard, unsigned int level, int replay);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
    float damage, int type, int strength, const void *position, const void *direction,
    Moby *source, int force);
extern void PLAYER_ShowPlayerWeapon__FP6PLAYERb(RATCHET *player, int show);
extern void WEAPON_SetNextWeapon__FP6PLAYERUi(RATCHET *player, unsigned int weapon);

static __inline__ void Normalize(VEC3 *v)
{
    float lengthSquared = v->x * v->x + v->y * v->y + v->z * v->z;
    float length;
    float scale;

    if (lengthSquared < 9.5367431640625e-07f) {
        return;
    }
    length = sqrtf(lengthSquared);
    scale = 1.0f / length;
    v->x *= scale;
    v->y *= scale;
    v->z *= scale;
}

static __inline__ void ClampMin(float *value, float min)
{
    if (*value < min) {
        *value = min;
    }
}

static __inline__ void SetHeight(RATCHET *self, float y)
{
    self->easedHeight.speed = 0.0f;
    self->pos.y = y;
    self->easedHeight.target = y;
    self->easedHeight.value = y;
}

int RATCHET_JumpFallCheckLanding__FP7RATCHET(RATCHET *self)
{
    float groundY;
    float waterY;
    int status;
    int ground;
    int inWater;
    float height;

    if (self->jumpPhase == 2) {
        groundY = 0.0f;
        waterY = 0.0f;
        ground = PLAYER_CheckGroundCollNormal__FP6PLAYERPfffT1P15PLR_FALL_STATUSP4VEC3(
            self, &groundY, 0.0f, g_plr_line_coll_y_ofs, &waterY, &status, &self->slideDirection);
        inWater = 0;
        if (status == 2 && self->pos.y < waterY) {
            if (waterY - groundY > G_plr_wade_water_height) {
                SetHeight(self, waterY);
                self->fallSpeed = 0.0f;
                RATCHET_SetInWaterState__FP7RATCHET(self);
                return 1;
            }
            inWater = 1;
        }
        if (self->unk_2C0 != 0.0f) {
            height = self->pos.y;
            if (height <= groundY) {
                self->pos.y = groundY;
            }
            self->slideDirection.y = 0.0f;
            self->slideSpeed = 0.08f;
            Normalize(&self->slideDirection);
            if (ground == 5) {
                return 0;
            }
            if (groundY < height) {
                return 0;
            }
        }
        if (ground == 5) {
            self->pos.y = groundY;
            if (self->state == 4 || self->state == 0xD || self->state == 0xF || self->state == 0x10
                || self->state == 0x45 || self->state == 0x46 || self->state == 0x4B
                || self->state == 0x4C) {
                if (self->state == 0xD || self->state == 0xF || self->state == 0x10
                    || self->state == 0x45 || self->state == 0x46 || self->state == 0x4B
                    || self->state == 0x4C) {
                    ClampMin(&self->fallSpeed, -0.285f);
                    self->anim = 5;
                    MOBY_BlendMobyAnim__FP4MobyUifbT3f(self->moby, 5, 0.2f, 0, 1, 0.0f);
                    if (self->helipack != 0) {
                        Helipack_Contract__FP4Moby(self->helipack);
                    }
                }
                self->state = 0x2F;
                self->slideSpeed = 0.08f;
            }
            self->slideDirection.y = 0.0f;
            Normalize(&self->slideDirection);
        }
        if (ground == 6 && self->pos.y <= groundY && self->state != 0x3A && self->nextState != 0x3A) {
            ground = 0;
            PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(
                ENEMYSTATS_GetHazardDamage__F29EnemyStats_GeneralizedHazardsUib(
                    0, G_levelId, GLOBALVARS_IsInReplayMode__Fv()),
                3, 1, 0, 0, 0, 0);
        }
        if (ground == 0) {
            SetHeight(self, groundY);
            if (!(self->moby->flags & 0x20)) {
                PLAYER_ShowPlayerWeapon__FP6PLAYERb(self, 1);
            }
            if (self->previousWeapon != 0 && self->weaponId == 0x16) {
                WEAPON_SetNextWeapon__FP6PLAYERUi(self, self->previousWeapon);
            }
            self->nextState = 5;
            if (inWater) {
                if (waterY - groundY > G_plr_wade_water_height) {
                    RATCHET_SetInWaterState__FP7RATCHET(self);
                } else if (groundY < waterY) {
                    RATCHET_Wade__FP7RATCHETf(self, waterY);
                }
            }
            if (self->fallSpeed <= -0.38f) {
                self->landTime = 14.0f * (1.0f / 50.0f);
            } else if (self->fallSpeed <= -0.156f) {
                self->landTime = 6.0f * (1.0f / 50.0f);
            } else {
                self->landTime = 0.0f;
            }
            self->fallSpeed = 0.0f;
            return 1;
        }
    }
    return 0;
}
