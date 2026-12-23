/* Lvl02GuyWire_Explode__FP4Moby -- 264 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the wire: throws its pieces, with smoke at each of them, plays the sound
 * and removes the object.
 */

typedef struct VEC3 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
} VEC3;

typedef struct VEC4 {
    float x;                        /* 0x00 */
    float y;                        /* 0x04 */
    float z;                        /* 0x08 */
    float w;                        /* 0x0C */
} VEC4;

typedef struct Moby {
    char pad_00[0x30];
    VEC3 pos;                       /* 0x30 */
    char pad_3C[8];
    unsigned char form;             /* 0x44 */
    unsigned char mode;             /* 0x45 */
    unsigned char phase;            /* 0x46 */
    char pad_47[0xD];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
    unsigned int door;              /* 0x5C */
    char pad_60[4];
    int flags;                      /* 0x64 */
    char pad_68[4];
    unsigned int color;             /* 0x6C */
    int target;                     /* 0x70 */
    unsigned short drawFlags;       /* 0x74 */
    unsigned char drawDistance;     /* 0x76 */
    unsigned char updateDistance;   /* 0x77 */
    char pad_78[3];
    unsigned char group;            /* 0x7B */
    char pad_7C[4];
} Moby;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

struct ApeGeomDef;

/* The pieces that one form of a breakable object falls into. */
typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    LWMODEL_File *models;           /* 0x20 */
    char pad_24[4];
    int count;                      /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

extern LWSHRAPNEL_Group D_L04_003D30A8[];

extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
                                                                      const Moby *moby,
                                                                      const VEC3 **positions);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *model, const struct ApeGeomDef *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *pos, float radius);
extern int SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(unsigned int bank, unsigned int id,
                                                         const VEC3 *pos, float f0, float f1,
                                                         int flag, float f2, float f3, float f4);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);

void Lvl02GuyWire_Explode__FP4Moby(Moby *self)
{
    const VEC3 *positions[16];
    LWSHRAPNEL_Group *group = &D_L04_003D30A8[self->form];
    int i;

    LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, self, positions);
    for (i = 0; i < group->count; i++) {
        const VEC3 *pos = positions[i];

        if (pos != 0) {
            BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                pos, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                         &group->models[i], 0)->w);
        }
    }
    SOUND_PlayPositionalSound__FUiUiPC4VEC3ffbfff(0x6DBE0EA3, 0x048BACA8, &self->pos, 1.0f, 1.0f, 1,
                                                  1.0f, 1.0f, 1.0f);
    MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
}
