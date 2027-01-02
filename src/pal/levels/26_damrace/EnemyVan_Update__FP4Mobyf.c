/* EnemyVan_Update__FP4Mobyf -- 348 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Updates the enemy van: it waits until the player enters its trigger, then
 * starts driving; once finished it is reset.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[9];
    unsigned char mode;             /* 0x45 */
    char pad_46[0xE];
    struct VanParams *params;       /* 0x54 */
    struct VehicleEnemy *state;     /* 0x58 */
    char pad_5C[8];
    int flags;                      /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct VanParams {
    void *section;                  /* 0x00 */
    void *trigger;                  /* 0x04 */
    float delay;                    /* 0x08, seconds */
} VanParams;

typedef struct VehicleEnemy {
    char pad_00[0x44];
    VEC3 velocity;                  /* 0x44 */
    char pad_50[0x40];
    float yaw;                      /* 0x90 */
    int field_94;                   /* 0x94 */
} VehicleEnemy;

extern void *g_vsPCurrentSection;
typedef struct MobyRef { Moby *moby; } MobyRef;
extern MobyRef g_cvPMoby;
extern int VehicleSectionEnder_IsEnding__Fv(void);
extern int TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(const void *trigger, const VEC3 *point);
extern float ClankVehicle_GetYaw__FPC4Moby(const Moby *moby);
extern float MobyUtil_GetEnemyAttackDelayCoefficient__Fv(void);
extern float VehicleEnemy_GetPauseTimeModifier__Fv(void);
extern void VehicleEnemy_Create__FP4Moby(Moby *moby);
extern void EnemyVan_UpdateNormal__FP4Moby(Moby *moby);
extern void MOBY_Reset__FP4Moby(Moby *moby);

static __inline__ void Vec3Zero(VEC3 *v) { v->x = 0.0f; v->y = 0.0f; v->z = 0.0f; }

void EnemyVan_Update__FP4Mobyf(Moby *self, float dt)
{
    VehicleEnemy *state = self->state;
    VanParams *params = self->params;

    Vec3Zero(&state->velocity);
    switch (self->mode) {
    case 0:
        if (g_vsPCurrentSection == params->section && !VehicleSectionEnder_IsEnding__Fv()
            && TRIGGER_CheckPointInside__FPC7TriggerPC4VEC3(params->trigger, &g_cvPMoby.moby->pos)) {
            self->mode = 1;
            self->flags &= ~0x20;
            state->yaw = ClankVehicle_GetYaw__FPC4Moby(g_cvPMoby.moby);
            state->field_94 = 0;
            self->timer = (int)(params->delay * 25.0f)
                + MobyUtil_GetEnemyAttackDelayCoefficient__Fv() * 25.0f * VehicleEnemy_GetPauseTimeModifier__Fv();
            VehicleEnemy_Create__FP4Moby(self);
        }
        break;
    case 1:
        EnemyVan_UpdateNormal__FP4Moby(self);
        break;
    case 2:
        MOBY_Reset__FP4Moby(self);
        break;
    }
}
