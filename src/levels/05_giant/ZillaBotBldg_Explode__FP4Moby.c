/* ZillaBotBldg_Explode__FP4Moby -- 396 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Destroys the building: shakes the camera, spawns a shock wave, breaks the model into
 * shrapnel with a puff of smoke for each piece and plays the sound.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    char pad_46[0x1E];
    unsigned int flags;             /* 0x64 */
    char pad_68[8];
    float timer;                    /* 0x70 */
} Moby;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int numPieces;                  /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

struct FlatShockWave_Params;
struct ApeGeomDef;

extern int D_L05_00203634;
extern struct FlatShockWave_Params D_L05_00203640;
extern LWSHRAPNEL_Group D_L05_00337590[];

extern void CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(const VEC3 *pos, float a, float b, float c, float d, float e,
                                                     float f);
extern int FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(VEC3 *pos, struct FlatShockWave_Params *params,
                                                                int system);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group, const Moby *moby,
                                                                      const VEC3 **pieces);
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const struct ApeGeomDef *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id, const VEC3 *pos,
                                                         float volume, float pitch, int a, float b, float c, float d);

static __inline__ void VEC_Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void ZillaBotBldg_Explode__FP4Moby(Moby *self)
{
    VEC3 wavePos;
    const VEC3 *pieces[16];
    LWSHRAPNEL_Group *group;
    int i;

    CAMSHAKE_EmitRadialForce__FPC4VEC3ffffff(&self->pos, 225.0f, 900.0f, 1000.0f, 12.0f, 15.0f, 1.5f);
    self->mode = 3;
    self->timer = 0.0f;
    self->flags |= 0x20;

    VEC_Copy(&wavePos, &self->pos);
    wavePos.y += 3.0f;
    FlatShockWave_Spawn__FP4VEC3P20FlatShockWave_Paramsi(&wavePos, &D_L05_00203640, D_L05_00203634);

    group = &D_L05_00337590[self->form];
    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, pieces);
    for (i = 0; i < group->numPieces; i++) {
        const VEC3 *piece = pieces[i];

        if (piece != 0)
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(&group->models[i], 0)->radius);
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x5F81BFD2, &self->pos, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
}
