/* Blaster_Fire__FP4MobyPC4VEC4T1Sc -- 256 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fires one shot from every muzzle of the given gun along the direction and
 * returns whether a shot was created. The first vector is never read, and the
 * count is cleared before the call that always sets it, as in the original.
 */

typedef struct Moby Moby;

/* State of the blaster: both guns, the light and the glow. */
typedef struct BlasterState {
    char pad_00[4];
    float field_04;                 /* 0x04 */
    unsigned int field_08;          /* 0x08 */
    Moby *second;                   /* 0x0C */
    char pad_10[0x58];
    char light[0x24];               /* 0x68 */
    char glow[0x28];                /* 0x8C */
    float timer;                    /* 0xB4 */
    char pad_B8[1];
    unsigned char field_B9;         /* 0xB9 */
} BlasterState;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

typedef struct GadgetData {
    char pad_00[0x5C];
    unsigned int level;             /* 0x5C */
    int ammo;                       /* 0x60 */
} GadgetData;

struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44[0x14];
    BlasterState *state;            /* 0x58 */
};

extern GadgetData *GADGET_GetData__FUi(unsigned int gadget);
extern void Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(Moby *self, VEC4 *pos, unsigned int *count,
    signed char gun);
extern int Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(Moby *self, const VEC4 *pos, const VEC4 *dir,
    unsigned int level);
extern void Blaster_HasFired__FP4MobyScSc(Moby *self, signed char gun, signed char count);

int Blaster_Fire__FP4MobyPC4VEC4T1Sc(Moby *self, const VEC4 *target, const VEC4 *dir,
    signed char gun)
{
    GadgetData *data;
    int fired;
    VEC4 pos[2];
    unsigned int count;
    unsigned int i;

    if (self->type->id != 0xE997AD78) {
        return 0;
    }
    data = GADGET_GetData__FUi(2);
    fired = 0;
    count = 0;
    Blaster_GetShotPos__FP4MobyP4VEC4PUiSc(self, pos, &count, gun);
    for (i = 0; i < count; i++) {
        if (Blaster_CreateShot__FP4MobyPC4VEC4T1Ui(self, &pos[i], dir, data->level)) {
            fired = 1;
        }
    }
    if (fired) {
        Blaster_HasFired__FP4MobyScSc(self, gun, count);
        return 1;
    }
    return 0;
}
