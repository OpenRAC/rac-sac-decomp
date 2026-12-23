/* ZillaBotCapacitor_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0 -- 432 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Counts the hits the giant robot lands on the capacitor: it takes the next damaged
 * form and throws off shrapnel at each threshold, and is destroyed by the sixth hit.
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

typedef struct Sphere {
    float pos[3];                   /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct MobyType {
    char pad_00[0x30];
    unsigned int id;                /* 0x30 */
} MobyType;

struct ApeObj;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    char pad_44;
    unsigned char mode;             /* 0x45 */
    char pad_46[6];
    struct ApeObj *object;          /* 0x4C */
    char pad_50[4];
    void *params;                   /* 0x54 */
    void *state;                    /* 0x58 */
} Moby;

typedef struct CapacitorParams {
    Moby *body;                     /* 0x00 */
} CapacitorParams;

typedef struct CapacitorState {
    char pad_00[0x24];
    unsigned char hits;             /* 0x24 */
    unsigned char stage;            /* 0x25 */
} CapacitorState;

struct ApeGeomDef;

typedef struct LWMODEL_File {
    char pad_00[0x34];
} LWMODEL_File;

typedef struct LWSHRAPNEL_Group {
    char pad_00[0x20];
    const LWMODEL_File *pieces;     /* 0x20 */
    char pad_24[4];
    int numPieces;                  /* 0x28 */
    char pad_2C[8];
} LWSHRAPNEL_Group;

extern const int D_L05_00239170[];
extern const unsigned int D_L05_002391F8[];
extern LWSHRAPNEL_Group D_L05_003376FC[];

extern void ZillaBot_AlertCapacitorDestroyed__FP4Moby(Moby *moby);
extern void MOBY_DestroyMoby__FP4MobybN21(Moby *moby, int flag1, int flag2, int flag3);
extern int MOBY_ChangeForm__FP4MobyUi(Moby *moby, unsigned int form);
extern void SetVisible__6ApeObjbT1(struct ApeObj *self, int visible, int recurse);
extern void LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(LWSHRAPNEL_Group *group,
                                                                      const Moby *moby,
                                                                      const VEC3 **positions);
extern const Sphere *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
    const LWMODEL_File *file, const struct ApeGeomDef *geom);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float radius);

int ZillaBotCapacitor_Damage__FP4Mobyf14MobyDamageType18MobyDamageStrengthPC4VEC4T4T0(
    Moby *self, float damage, int type, int strength, const VEC4 *position, const VEC4 *direction,
    Moby *source)
{
    CapacitorState *state = self->state;
    CapacitorParams *params = self->params;

    if (state->hits >= 6 || self->mode == 0)
        return 0;

    if (source->type->id == 0x3E24ECCB) {
        state->hits++;
        if (state->hits >= 6) {
            ZillaBot_AlertCapacitorDestroyed__FP4Moby(self);
            self->mode = 2;
            MOBY_DestroyMoby__FP4MobybN21(params->body, 1, 1, 1);
            MOBY_DestroyMoby__FP4MobybN21(self, 1, 1, 1);
            return 3;
        }
        if (state->hits == D_L05_00239170[state->stage]) {
            const VEC3 *positions[16];
            LWSHRAPNEL_Group *group;
            int i;

            state->stage++;
            MOBY_ChangeForm__FP4MobyUi(params->body, D_L05_002391F8[state->stage]);
            if (params->body->object != 0)
                SetVisible__6ApeObjbT1(params->body->object, 1, 0);
            group = &D_L05_003376FC[state->stage];
            LWSHRAPNEL_GroupEmit__FP16LWSHRAPNEL_GroupPC4MobyPPC4VEC3(group, params->body, positions);
            for (i = 0; i < group->numPieces; i++) {
                const VEC3 *piece = positions[i];

                if (piece != 0)
                    BREAKABLE_EmitSmokePiece__FPC4VEC3f(
                        piece, LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(
                                   &group->pieces[i], 0)->radius);
            }
        }
    }
    return 2;
}
