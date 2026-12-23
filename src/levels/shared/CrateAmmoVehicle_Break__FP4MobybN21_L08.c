/* CrateAmmoVehicle_Break__FP4MobybN21 -- 320 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks a vehicle ammo crate: emits its chunks and sound, and leaves the ammo
 * powerup that suits the player's vehicle.
 */

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct VehicleTable {
    char pad_00[0x18];
    short delta;                    /* 0x18 */
    short index;                    /* 0x1A */
    int (*getAmmoKind)(void *self); /* 0x1C */
} VehicleTable;

typedef struct Vehicle {
    char pad_00[0xF0];
    const VehicleTable *table;      /* 0xF0 */
} Vehicle;

typedef struct Moby {
    char pad_00[0x30];
    VEC4 pos;                       /* 0x30 */
    char pad_40[0x18];
    void *state;                    /* 0x58 */
} Moby;

typedef struct SOUND_ASSET_HANDLE SOUND_ASSET_HANDLE;

extern const SOUND_ASSET_HANDLE D_L08_00321980[];
extern Moby *g_cvPMoby;

extern void CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(const void *matrix, int type);
extern void CrateShared_Break__FP4Moby(Moby *moby);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
    const SOUND_ASSET_HANDLE *sound, const VEC4 *pos, float volume, float pitch, int flag, float a, float b, float c);
extern Moby *MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(unsigned int type, unsigned int id, const void *matrix, int form);
extern void CrateAmmoVehicle_Delete__FP4MobybT0T1(Moby *moby, int byPlayer, Moby *powerup, int permanent);

static __inline__ int GetAmmoKind(Vehicle *vehicle)
{
    return vehicle->table->getAmmoKind((char *)vehicle + vehicle->table->delta);
}

static __inline__ void CopyVec(VEC4 *dst, const VEC4 *src)
{
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = src->w;
}

int CrateAmmoVehicle_Break__FP4MobybN21(Moby *self, int byPlayer, int silent, int permanent)
{
    Moby *powerup;
    int kind;

    if (!silent) {
        CrateChunkController_EmitChunks__FPC7MATRIX49CrateType(self, 3);
        CrateShared_Break__FP4Moby(self);
        SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(
            D_L08_00321980, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    }

    powerup = 0;
    kind = GetAmmoKind(g_cvPMoby->state);
    if (kind == 1) {
        powerup = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x50DD2A61, 0x25321B26, self, 0);
    } else if (kind == 0) {
        powerup = MOBY_CreateMoby__FUiUiPC7MATRIX4Uc(0x50DD2A61, 0x4531D46D, self, 0);
    }
    if (powerup != 0) {
        CopyVec(&powerup->pos, &self->pos);
        powerup->pos.y += 0.2f;
    }
    CrateAmmoVehicle_Delete__FP4MobybT0T1(self, byPlayer, powerup, permanent);
    return 1;
}
