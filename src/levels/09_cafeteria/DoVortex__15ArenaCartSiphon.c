/* DoVortex__15ArenaCartSiphon -- 116 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Draws the vortex cone at the point the liquid pours from. The middle of the stream
 * is worked out as for the pouring itself, but the drawing does not need it.
 * The retail code computes and stores it too, and never reads it.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct Cylinder_Config Cylinder_Config;

typedef struct ArenaCartSiphon {
    char pad_00[0x40];
    VEC3 pos;                       /* 0x40 */
    char pad_4C[4];
    VEC3 pourPos;                   /* 0x50 */
} ArenaCartSiphon;

extern const VEC3 G_UpVector;
extern unsigned int D_L09_00294EEC;
extern Cylinder_Config g_aCartSiphon_coneConfig;

extern void Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(unsigned int material, const VEC3 *pos, const VEC3 *axis, Cylinder_Config *config, const VEC3 *up);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void DoVortex__15ArenaCartSiphon(ArenaCartSiphon *self)
{
    VEC3 pos;
    float half;

    Copy(&pos, &self->pourPos);
    half = (self->pourPos.y - self->pos.y) * 0.5f;
    pos.y -= half;
    Cylinder_Draw__FUiPC4VEC3T1P15Cylinder_ConfigT1(D_L09_00294EEC, &self->pourPos, &G_UpVector, &g_aCartSiphon_coneConfig, &G_UpVector);
}
