/* ClankHoverBoat_PostAnimCallback__FP4Moby -- 1004 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * After animation, updates the water spray on both sides of the boat and its trails: one trail while
 * the hull is in the water, two when the boat rides on its hydrofoils.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x, y, z, w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 row[4];                    /* 0x00 */
} MATRIX4;

typedef struct BoatTrail {
    char pad_00[0x20];
} BoatTrail;

typedef struct BoatSpray {
    char pad_00[4];
} BoatSpray;

typedef struct HoverBoatVars {
    char pad_00[0xC];
    VEC3 velocity;                  /* 0x0C */
    char pad_18[6];
    unsigned char onWater;          /* 0x1E */
    char pad_1F[0xD];
    float speed;                    /* 0x2C */
    char pad_30[0x14];
    VEC3 sprayVelocity;             /* 0x44 */
    char pad_50[0xA4];
    int mode;                       /* 0xF4 */
    char pad_F8[0xE4];
    char effects[4];                /* 0x1DC */
    float hydrofoil;                /* 0x1E0 */
    char pad_1E4[0x18];
    BoatTrail hullTrail;            /* 0x1FC */
    BoatTrail foilTrail[2];         /* 0x21C */
    BoatSpray spray[2];             /* 0x25C */
} HoverBoatVars;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    char pad_40[0x18];
    HoverBoatVars *state;           /* 0x58 */
} Moby;

extern const VEC3 D_L17_0022F220;
extern const VEC3 D_L17_0022F230;
extern char D_L17_0022F240[];
extern char D_L17_0032CDF0[];

extern float sqrtf(float x);
extern void ClankVehicleHover_PostAnimCallback__FP4Moby(Moby *self);
extern void PostAnimCallback__21EffectCallbackManagerP4Moby(void *self, Moby *object);
extern void MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(const Moby *moby, MATRIX4 *out, unsigned int bone,
    int flag, int scaled);
extern void VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(VEC3 *out, const MATRIX4 *m, const VEC3 *v);
extern void BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(BoatTrail *trail, const VEC3 *pos,
    const VEC3 *velocity, const VEC3 *up, const void *config, float strength, int reset);
extern void BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(BoatSpray *spray,
    const MATRIX4 *matrix, const VEC3 *velocity, float speed, const VEC3 *offset, const void *config);

static __inline__ void SetPosition(MATRIX4 *m, const VEC4 *pos)
{
    m->row[3].x = pos->x;
    m->row[3].y = pos->y;
    m->row[3].z = pos->z;
    m->row[0].w = 0.0f;
    m->row[1].w = 0.0f;
    m->row[2].w = 0.0f;
    m->row[3].w = 1.0f;
}

static __inline__ void Set(VEC3 *out, float x, float y, float z)
{
    out->x = x;
    out->y = y;
    out->z = z;
}

static __inline__ void Blend(VEC3 *out, const VEC3 *a, const VEC3 *b, float t)
{
    float s = 1.0f - t;

    out->x = a->x * s + b->x * t;
    out->y = a->y * s + b->y * t;
    out->z = a->z * s + b->z * t;
}

void ClankHoverBoat_PostAnimCallback__FP4Moby(Moby *self)
{
    HoverBoatVars *vars = self->state;

    ClankVehicleHover_PostAnimCallback__FP4Moby(self);
    PostAnimCallback__21EffectCallbackManagerP4Moby(vars->effects, self);
    if (vars->mode != 8 && vars->onWater) {
        MATRIX4 bone;
        MATRIX4 matrix;
        VEC3 offset;
        VEC3 pos;
        float scaleX, scaleY, scaleZ;

        MOBY_GetBoneWorldMatrix__FPC4MobyP7MATRIX4UibT3(self, &bone, 13, 1, 0);
        scaleZ = 1.0f / sqrtf(bone.row[2].x * bone.row[2].x + bone.row[2].y * bone.row[2].y
            + bone.row[2].z * bone.row[2].z);
        matrix.row[1].x = scaleZ * bone.row[2].x;
        matrix.row[1].y = scaleZ * bone.row[2].y;
        matrix.row[1].z = scaleZ * bone.row[2].z;
        scaleY = 1.0f / sqrtf(bone.row[1].x * bone.row[1].x + bone.row[1].y * bone.row[1].y
            + bone.row[1].z * bone.row[1].z);
        matrix.row[0].x = scaleY * bone.row[1].x;
        matrix.row[0].y = scaleY * bone.row[1].y;
        matrix.row[0].z = scaleY * bone.row[1].z;
        scaleX = 1.0f / sqrtf(bone.row[0].x * bone.row[0].x + bone.row[0].y * bone.row[0].y
            + bone.row[0].z * bone.row[0].z);
        matrix.row[2].x = scaleX * bone.row[0].x;
        matrix.row[2].y = scaleX * bone.row[0].y;
        matrix.row[2].z = scaleX * bone.row[0].z;
        SetPosition(&matrix, &bone.row[3]);
        if (vars->hydrofoil == 0.0f) {
            Set(&offset, 0.15f, D_L17_0022F220.y, D_L17_0022F220.z);
            BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(&vars->hullTrail,
                (const VEC3 *)&self->matrix.row[3], &vars->velocity, (const VEC3 *)&self->matrix.row[2],
                D_L17_0022F240, 1.0f, 0);
        } else {
            Blend(&offset, &D_L17_0022F220, &D_L17_0022F230, vars->hydrofoil * 2.0f);
        }
        BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&vars->spray[0], &matrix,
            &vars->sprayVelocity, vars->speed, &offset, D_L17_0032CDF0);
        if (vars->hydrofoil != 0.0f) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &matrix, &offset);
            BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(&vars->foilTrail[0], &pos,
                &vars->velocity, (const VEC3 *)&self->matrix.row[2], D_L17_0022F240, 1.0f, 0);
        }
        offset.x = -offset.x;
        BoatSpray_Update__FP9BoatSprayPC7MATRIX4PC4VEC3fT2PC15BoatSprayConfig(&vars->spray[1], &matrix,
            &vars->sprayVelocity, vars->speed, &offset, D_L17_0032CDF0);
        if (vars->hydrofoil != 0.0f) {
            VEC_MulMat4Vec3__FP4VEC3PC7MATRIX4PC4VEC3(&pos, &matrix, &offset);
            BoatTrail_Update__FP9BoatTrailPC4VEC3N21PC15BoatTrailConfigfb(&vars->foilTrail[1], &pos,
                &vars->velocity, (const VEC3 *)&self->matrix.row[2], D_L17_0022F240, 1.0f, 0);
        }
    }
}
