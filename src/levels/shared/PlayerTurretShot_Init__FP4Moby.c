/* PlayerTurretShot_Init__FP4Moby -- 216 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets up a player turret shot: binds the shot texture, clears its state,
 * rebuilds the moby's axes around its forward direction and refreshes the
 * bullet trail configuration.
 */

typedef struct VEC3 {
    float x;                        /* 0x0 */
    float y;                        /* 0x4 */
    float z;                        /* 0x8 */
} VEC3;

typedef struct BulletTrailConfig BulletTrailConfig;

typedef struct Material {
    unsigned int id;                /* 0x0 */
} Material;

typedef struct TextureHandle {
    int handle;                     /* 0x0 */
} TextureHandle;

typedef struct ShotState {
    char pad_00[0xC];
    unsigned char hit;              /* 0x0C */
} ShotState;

typedef struct Moby {
    VEC3 left;                      /* 0x00 */
    char pad_0C[4];
    VEC3 forward;                   /* 0x10 */
    char pad_1C[4];
    VEC3 up;                        /* 0x20 */
    char pad_2C[0x2C];
    ShotState *state;               /* 0x58 */
    char pad_5C[8];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    int field_70;                   /* 0x70 */
} Moby;

extern TextureHandle D_L14_00350154;
extern Material g_Shot_Material;
extern BulletTrailConfig D_L14_00295E58;

extern unsigned int DRAW_SetMaterialTexHandle__FUii(unsigned int material, int handle);
extern void RefreshBulletTrailConfig__FP17BulletTrailConfig(BulletTrailConfig *config);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Cross(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->y * b->z - a->z * b->y;
    out->y = a->z * b->x - a->x * b->z;
    out->z = a->x * b->y - a->y * b->x;
}

int PlayerTurretShot_Init__FP4Moby(Moby *self)
{
    self->field_70 = 0;
    g_Shot_Material.id = DRAW_SetMaterialTexHandle__FUii(g_Shot_Material.id, D_L14_00350154.handle);
    self->state->hit = 0;
    self->flags |= 0x20;
    Copy(&self->left, &self->up);
    Cross(&self->up, &self->left, &self->forward);
    RefreshBulletTrailConfig__FP17BulletTrailConfig(&D_L14_00295E58);
    return 1;
}
