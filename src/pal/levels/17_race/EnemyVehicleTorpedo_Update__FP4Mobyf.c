/* EnemyVehicleTorpedo_Update__FP4Mobyf -- 500 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Runs the torpedo by mode: growing after it appears, held, falling through
 * the air and running in the water.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct Moby Moby;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;            /* 0x30 */
} MobyType;

typedef struct TorpedoState {
    Moby *target;               /* 0x00 */
    Moby *owner;                /* 0x04 */
    float turnSpeed;            /* 0x08 */
    int spray;                  /* 0x0C */
    char trail[0x20];           /* 0x10 */
    unsigned char homing;       /* 0x30 */
    char pad_31[3];
    VEC3 offset;                /* 0x34 */
    float fallSpeed;            /* 0x40 */
    float scale;                /* 0x44 */
    int unk_48;                 /* 0x48 */
    unsigned int sound;         /* 0x4C */
    unsigned char dodged;       /* 0x50 */
} TorpedoState;

struct Moby {
    VEC3 right;                 /* 0x00 */
    float rightW;
    VEC3 up;                    /* 0x10 */
    float upW;
    VEC3 forward;               /* 0x20 */
    float forwardW;
    VEC3 pos;                   /* 0x30 */
    float posW;
    MobyType *type;             /* 0x40 */
    unsigned char form;         /* 0x44 */
    unsigned char mode;         /* 0x45 */
    char pad_46[0x58 - 0x46];
    TorpedoState *state;        /* 0x58 */
    char pad_5C[0x64 - 0x5C];
    unsigned int flags;         /* 0x64 */
    char pad_68[0x70 - 0x68];
    float timer;                /* 0x70 */
};

extern void MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(int op, MATRIX4 *m, float x, float y, float z);

static __inline__ void VecCopy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void ScaleMoby(Moby *self, float scale)
{
    MatrixMulAssign__F17MatrixOpScaleEnumP7MATRIX4fff(0, (MATRIX4 *)self, scale, scale, scale);
}

typedef struct VEC2 {
    float x, y;
} VEC2;

extern void EnemyVehicleTorpedo_AirEffects__FP4Moby(Moby *self);
extern void EnemyVehicleTorpedo_UpdateFiring__FP4MobyP4VEC2(Moby *self, VEC2 *heading);
extern int EnemyVehicleTorpedo_UpdateMatrix__FP4MobyPC4VEC2f(Moby *self, const VEC2 *heading, float height);
extern void EnemyVehicleTorpedo_WaterEffects__FP4MobyP4VEC3(Moby *self, VEC3 *previous);

void EnemyVehicleTorpedo_Update__FP4Mobyf(Moby *self, float dt)
{
    TorpedoState *state = self->state;
    VEC3 previous;
    VEC2 heading;

    VecCopy(&previous, &self->pos);
    switch (self->mode) {
    case 0:
        self->timer += 1.0f;
        if (self->timer >= 12.0f) {
            state->scale = 0.4f;
            self->mode = 1;
        } else {
            state->scale = self->timer / 12.0f * 0.2f + 0.2f;
        }
        break;
    case 1:
        EnemyVehicleTorpedo_AirEffects__FP4Moby(self);
        break;
    case 2:
        state->fallSpeed -= 10.0f * (1.0f / 25.0f) * (1.0f / 25.0f);
        self->pos.y += state->fallSpeed;
        EnemyVehicleTorpedo_UpdateFiring__FP4MobyP4VEC2(self, &heading);
        if (self->flags & 6) {
            break;
        }
        if (EnemyVehicleTorpedo_UpdateMatrix__FP4MobyPC4VEC2f(self, &heading, 0.2f)) {
            self->mode = 3;
        } else {
            EnemyVehicleTorpedo_AirEffects__FP4Moby(self);
        }
        ScaleMoby(self, state->scale);
        break;
    case 3:
        EnemyVehicleTorpedo_UpdateFiring__FP4MobyP4VEC2(self, &heading);
        if (self->flags & 6) {
            break;
        }
        EnemyVehicleTorpedo_UpdateMatrix__FP4MobyPC4VEC2f(self, &heading, 0.5f);
        EnemyVehicleTorpedo_WaterEffects__FP4MobyP4VEC3(self, &previous);
        ScaleMoby(self, state->scale);
        break;
    }
}
