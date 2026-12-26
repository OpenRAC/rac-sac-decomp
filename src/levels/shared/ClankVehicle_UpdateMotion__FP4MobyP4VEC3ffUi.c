/* ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi -- 520 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Per-frame control of Clank's vehicle: keeps the health display current, tracks
 * the held jump button, eases the speed and passes the steering angle on.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct PLAYER {
    char pad_00[0x274];
    float health;                           /* 0x274 */
    float maxHealth;                        /* 0x278 */
} PLAYER;

typedef struct VehicleConfig VehicleConfig;

typedef struct Vehicle {
    char pad_00[0x1E];
    unsigned char coasting;                 /* 0x1E */
    char pad_1F[0xD];
    float speed;                            /* 0x2C */
    float speedRate;                        /* 0x30 */
    char pad_34[0x3C];
    int holdFrames;                         /* 0x70 */
    int flags;                              /* 0x74 */
    char pad_78[0x74];
    const VehicleConfig *config;            /* 0xEC */
} Vehicle;

typedef struct Moby {
    char pad_00[0x58];
    Vehicle *state;                         /* 0x58 */
} Moby;

extern struct { PLAYER *player; } g_pActivePlayer;
extern void HUD_SetMaxHealth__Ff(float health);
extern void HUD_SetCurrentHealth__Ff(float health);
extern void PLAYER_Enable__Fb(int enable);
extern void ClankVehicle_UpdateEnd__FP4MobyP4VEC3(Moby *m, VEC3 *look);
extern void Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(Vehicle *v, float target, const VehicleConfig *c);
extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *m, VEC3 *look, float steer, const VehicleConfig *c);

/* Critically damped approach of a value to its target. */
static __inline__ void Ease(Vehicle *v, float target, float decay)
{
    float delta = v->speed - target;
    float step = (v->speedRate + delta) * decay;
    float next = step + delta * decay;

    v->speedRate = step - next;
    v->speed = next + target;
}

void ClankVehicle_UpdateMotion__FP4MobyP4VEC3ffUi(Moby *self, VEC3 *look, float steer, float throttle, unsigned int buttons)
{
    PLAYER *player = g_pActivePlayer.player;
    Vehicle *v;

    HUD_SetMaxHealth__Ff(player->maxHealth);
    HUD_SetCurrentHealth__Ff(player->health);
    PLAYER_Enable__Fb(0);
    v = self->state;
    if (v->flags & 0x40) {
        ClankVehicle_UpdateEnd__FP4MobyP4VEC3(self, look);
        return;
    }
    if (v->flags & 0x10) {
        if (buttons & 0x20) {
            buttons &= ~0x20;
        } else {
            v->flags &= ~0x10;
        }
    } else if (v->flags & 8) {
        if (v->holdFrames >= 30 || !(buttons & 0x20)) {
            v->flags = (v->flags & ~8) | 0x10;
        }
        v->holdFrames++;
    } else if (buttons & 0x20) {
        v->holdFrames = 0;
        v->flags |= 8;
    }
    if (v->coasting && (buttons & 0x20) && !(v->flags & 1)) {
        Ease(v, 0.14901334f, 0.36787945f);
    } else {
        Vehicle_UpdateSpeed__FP7VehiclefPC13VehicleConfig(v, (throttle + 1.0f) * 0.5f * 0.298026681f + 0.298026681f, v->config);
    }
    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(self, look, (steer + 1.0f) * 0.5f * 1.04719758f + -0.52359879f, v->config);
}
