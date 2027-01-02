/* ClankVehicle_UpdateEnd__FP4MobyP4VEC3 -- 116 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Lets the speed of the vehicle spring back to zero and applies its motion.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct VehicleConfig VehicleConfig;

typedef struct VehicleVars {
    char pad_00[0x2C];
    float speed;                    /* 0x2C */
    float speedRate;                /* 0x30 */
    char pad_34[0xB8];
    const VehicleConfig *config;    /* 0xEC */
} VehicleVars;

typedef struct Moby {
    char pad_00[0x58];
    VehicleVars *vars;              /* 0x58 */
} Moby;

extern void Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(Moby *moby, VEC3 *look, float steer, const VehicleConfig *config);

static __inline__ void SpringTo(float *x, float *vel, float goal, float step, float decay)
{
    float d = *x - goal;
    float v = (*vel + d * step) * decay;
    float n = v + d * decay;

    *x = n + goal;
    *vel = v - n * step;
}

void ClankVehicle_UpdateEnd__FP4MobyP4VEC3(Moby *self, VEC3 *look)
{
    VehicleVars *vars = self->vars;

    SpringTo(&vars->speed, &vars->speedRate, 0.0f, 2.0f * (1.0f / 25.0f), 0.935507f);
    Vehicle_UpdateMotion__FP4MobyP4VEC3fPC13VehicleConfig(self, look, 0.0f, vars->config);
}
