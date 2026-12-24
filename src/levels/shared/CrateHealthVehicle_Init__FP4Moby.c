/* CrateHealthVehicle_Init__FP4Moby -- 188 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a vehicle health crate: looks up the power-up type once, initializes
 * the common crate content and records the start position.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

struct MobyType;

typedef struct CrateHealthVehicleState {
    char common_00[0x18];
    VEC3 startPos;              /* 0x18 */
    struct Moby *powerup;       /* 0x24 */
    VEC3 velocity;              /* 0x28 */
    unsigned char spawned;      /* 0x34 */
} CrateHealthVehicleState;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
    char pad_3C[9];
    unsigned char mode;         /* 0x45 */
    char pad_46[0x12];
    CrateHealthVehicleState *state;     /* 0x58 */
    char pad_5C[8];
    unsigned int flags;         /* 0x64 */
    char pad_68[0xE];
    unsigned char drawDistance; /* 0x76 */
    unsigned char updateDistance;       /* 0x77 */
} Moby;

extern struct MobyType *g_pPowerupHealthVehicleType;

extern struct MobyType *MOBY_GetType__FUi(unsigned int id);
extern void CrateShared_Init__FP4MobyP18CrateCommonContent(Moby *self, CrateHealthVehicleState *content);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

int CrateHealthVehicle_Init__FP4Moby(Moby *self)
{
    CrateHealthVehicleState *state = self->state;

    if (g_pPowerupHealthVehicleType == 0) {
        g_pPowerupHealthVehicleType = MOBY_GetType__FUi(0x6D1996F8);
    }
    state->powerup = 0;
    self->mode = 0;
    CrateShared_Init__FP4MobyP18CrateCommonContent(self, state);
    self->flags |= 0x400;
    self->drawDistance = 0;
    self->updateDistance = 0;
    Copy(&state->startPos, &self->pos);
    Set(&state->velocity, 0.0f, 0.0f, 0.0f);
    state->spawned = 0;
    self->flags |= 0x20;
    return 1;
}
