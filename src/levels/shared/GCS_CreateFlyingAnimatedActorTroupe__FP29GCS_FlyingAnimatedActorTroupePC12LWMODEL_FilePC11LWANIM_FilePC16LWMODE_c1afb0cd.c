/* GCS_CreateFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupePC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_MaterialPC16LWANIM_StateInfoi -- 276 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Creates a troupe of flying animated actors: the common model part, one
 * animation state per description, the state table and the accumulator.
 */

struct LWMODEL_File;
struct LWANIM_File;
struct LWMODEL_Material;

typedef struct { char pad_00[0x1C]; } ACTOR_Troupe;
typedef struct { char pad_00[0x0C]; } GCS_AnimatedTroupeCommon;
typedef struct { char pad_00[0x08]; } LWANIM_Table;
typedef struct { char pad_00[0x04]; } LWANIM_Accumulator;
typedef struct { char pad_00[0x1C]; } LWANIM_State;
typedef struct { char pad_00[0x10]; } LWANIM_StateInfo;

typedef struct GCS_FlyingAnimatedActorTroupe {
    ACTOR_Troupe base;              /* 0x00 */
    GCS_AnimatedTroupeCommon common;    /* 0x1C */
    LWANIM_Table table;             /* 0x28 */
    LWANIM_Accumulator accumulator; /* 0x30 */
} GCS_FlyingAnimatedActorTroupe;

extern char D_L24_0025AB10[];

extern void ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(void *troupe, const void *type);
extern void *_Alloc__6ApeMemUi10ApeMemPooli(unsigned int size, int pool, int alignment);
extern void GCS_AnimatedTroupeCommonCreate__FP24GCS_AnimatedTroupeCommonPC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_Material(
    GCS_AnimatedTroupeCommon *common, const struct LWMODEL_File *model, const struct LWANIM_File *anim, const struct LWMODEL_Material *material);
extern void LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(LWANIM_State *state, const struct LWANIM_File *anim,
    const LWANIM_StateInfo *info, int count);
extern void LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(LWANIM_Table *table, LWANIM_State *states, int count);
extern void LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(LWANIM_Accumulator *accumulator);
extern void GCS_ResetFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupe(GCS_FlyingAnimatedActorTroupe *troupe);

static __inline__ void *AllocBytes(unsigned int size)
{
    return size != 0 ? _Alloc__6ApeMemUi10ApeMemPooli(size, 0, 16) : 0;
}

void GCS_CreateFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupePC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_MaterialPC16LWANIM_StateInfoi(
    GCS_FlyingAnimatedActorTroupe *troupe, const struct LWMODEL_File *model, const struct LWANIM_File *anim,
    const struct LWMODEL_Material *material, const LWANIM_StateInfo *infos, int numStates)
{
    LWANIM_State *states;
    int i;

    ACTOR_CreateTroupe__FP12ACTOR_TroupePC10ACTOR_Type(troupe, D_L24_0025AB10);
    GCS_AnimatedTroupeCommonCreate__FP24GCS_AnimatedTroupeCommonPC12LWMODEL_FilePC11LWANIM_FilePC16LWMODEL_Material(&troupe->common, model, anim, material);
    states = AllocBytes(numStates * sizeof(LWANIM_State));
    for (i = 0; i < numStates; i++, infos++) {
        LWANIM_State *state = &states[i];

        LWANIM_StateCreate__FP12LWANIM_StatePC11LWANIM_FilePC16LWANIM_StateInfoi(state, anim, infos, numStates);
    }
    LWANIM_TableCreate__FP12LWANIM_TableP12LWANIM_Statei(&troupe->table, states, numStates);
    LWANIM_AccumulatorCreate__FP18LWANIM_Accumulator(&troupe->accumulator);
    GCS_ResetFlyingAnimatedActorTroupe__FP29GCS_FlyingAnimatedActorTroupe(troupe);
}
