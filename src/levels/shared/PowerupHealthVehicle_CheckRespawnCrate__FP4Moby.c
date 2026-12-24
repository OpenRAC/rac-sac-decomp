/* PowerupHealthVehicle_CheckRespawnCrate__FP4Moby -- 232 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Once the vehicle has passed a health pickup, puts the pickup into a new crate, or
 * destroys it when the vehicle is in a tunnel or no crate can be made.
 */

typedef struct { float x, y, z, w; } VEC4;
typedef struct { VEC4 row[4]; } MATRIX4;

typedef struct PowerupData {
    char pad_00[0x30];
    struct Moby *crate;                     /* 0x30 */
} PowerupData;

typedef struct Moby {
    MATRIX4 matrix;                         /* 0x00 */
    char pad_40[5];
    unsigned char mode;                     /* 0x45 */
    char pad_46[0xE];
    PowerupData *data;                      /* 0x54 */
    char pad_58[0x23];
    unsigned char unk_7B;                   /* 0x7B */
} Moby;

extern Moby *g_cvPMoby;

extern void CrateHealthVehicle_PowerupStolen__FP4MobyT0(Moby *crate, Moby *powerup);
extern void CrateHealthVehicle_GivePowerup__FP4MobyT0(Moby *crate, Moby *powerup);
extern int VehicleTunnel_IsActive__Fv(void);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const MATRIX4 *m, int n);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

static __inline__ int IsBehind(const Moby *moby, const Moby *other)
{
    return moby->matrix.row[3].z + 1.0f < other->matrix.row[3].z;
}

void PowerupHealthVehicle_CheckRespawnCrate__FP4Moby(Moby *self)
{
    PowerupData *data = self->data;
    int passed = IsBehind(self, g_cvPMoby);

    if (passed) {
        if (data->crate != 0) {
            CrateHealthVehicle_PowerupStolen__FP4MobyT0(data->crate, self);
            data->crate = 0;
        }
        if (VehicleTunnel_IsActive__Fv()
            || (data->crate = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x58B3DE40, 0x189A6DE7, &self->matrix, 0)) == 0) {
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
        } else {
            CrateHealthVehicle_GivePowerup__FP4MobyT0(data->crate, self);
            data->crate->unk_7B = 0;
            self->mode = 6;
        }
    }
}
