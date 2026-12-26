/* func_L01_03A480 -- 880 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks one piece of a breakable object: smoke, sound, hides or swaps the
 * model, throws the debris pieces and pays out the bolts that have added up.
 *
 * Adapted from rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_02B900.c.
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

typedef struct MATRIX4 {
    VEC4 row[4];
} MATRIX4;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct LWSHRAPNEL_Trajectory {
    float field_00[4];
} LWSHRAPNEL_Trajectory;

typedef struct SOUND_ASSET_HANDLE {
    int bank;                       /* 0x00 */
    int id;                         /* 0x04 */
} SOUND_ASSET_HANDLE;

typedef struct BreakableKind {
    int firstPiece;                 /* 0x00 */
    int pieceCount;                 /* 0x04 */
    int stateBit;                   /* 0x08 */
    SOUND_ASSET_HANDLE sound;       /* 0x0C */
} BreakableKind;

typedef struct LWMODEL_File LWMODEL_File;
typedef struct ApeGeomDef ApeGeomDef;
typedef struct ApeObj ApeObj;

typedef struct ShrapnelPiece {
    char model[0x28];               /* 0x00, an LWMODEL_File */
    VEC3 spread;                    /* 0x28 */
} ShrapnelPiece;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[0x20];
    ShrapnelPiece *pieces;          /* 0x20 */
    char pad_24[0x10];
} LWSHRAPNEL_Troupe;

typedef struct GridHandle {
    unsigned short index;           /* 0x00 */
    unsigned char kind;             /* 0x02 */
    unsigned char grid;             /* 0x03 */
} GridHandle;

typedef struct Tie {
    char pad_00[0x48];
    ApeObj *apeObj;                 /* 0x48 */
    char pad_4C[8];
    GridHandle handle;              /* 0x54 */
    char pad_58[9];
    unsigned char flags;            /* 0x61 */
    char pad_62;
    unsigned char stateMask;        /* 0x63 */
} Tie;

typedef struct TieGroup {
    char pad_00[0x10];
    int *ties;                      /* 0x10 */
    char pad_14[4];
} TieGroup;

typedef struct UberBOG {
    char pad_00[0x24];
    TieGroup *groups;               /* 0x24 */
} UberBOG;

typedef struct PieceShape {
    char pad_00[0x5C];
    VEC3 center;                    /* 0x5C */
    float radius;                   /* 0x68 */
} PieceShape;

typedef struct BodyPart {
    char pad_00[0x14];
    PieceShape *shape;              /* 0x14 */
    char pad_18[0x1C];
} BodyPart;

typedef struct BodyDef {
    int field_00;                   /* 0x00 */
    BodyPart *parts;                /* 0x04 */
} BodyDef;

typedef struct Breakable {
    float matrix[8];                /* 0x00 */
    VEC3 impulse;                   /* 0x20 */
    char pad_2C[4];
    VEC3 position;                  /* 0x30 */
    char pad_3C[4];
    BodyDef *body;                  /* 0x40 */
    unsigned char kind;             /* 0x44 */
    unsigned char flags;            /* 0x45 */
    unsigned short tieOffset;       /* 0x46 */
} Breakable;

typedef struct BreakableGlobals {
    BreakableKind *kinds;           /* 0x000 */
    int kindCount;                  /* 0x004 */
    unsigned char group[256];       /* 0x008 */
    Breakable *breakables;          /* 0x108 */
    int breakableCount;             /* 0x10C */
    float boltShare;                /* 0x110 */
    float boltsPending;             /* 0x114 */
    int field_118;                  /* 0x118 */
    LWSHRAPNEL_Troupe troupe;       /* 0x11C */
} BreakableGlobals;

typedef struct AudioEventDef {
    float field_00;                 /* 0x00 */
    float field_04;                 /* 0x04 */
    float field_08;                 /* 0x08 */
    float field_0C;                 /* 0x0C */
    unsigned int type;              /* 0x10 */
    unsigned char field_14;         /* 0x14 */
} AudioEventDef;

typedef struct WorldGrid {
    char pad_00[0x68];
} WorldGrid;

extern BreakableGlobals g_breakable;
extern BodyDef D_L01_0031B630;
extern WorldGrid G_dynaGrid[];
extern UberBOG *G_UberBOG;
extern AudioEventDef D_L01_00293F18;
extern unsigned char D_L01_00253FCC;

extern int rand(void);
extern float sqrtf(float x);
extern float floorf(float x);
extern void MatrixMul__FP7MATRIX421MatrixOpTranslateEnumPC7MATRIX4fff(MATRIX4 *out, int op, const Breakable *matrix, float x, float y, float z);
extern void MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC7MATRIX4fff(MATRIX43 *out, int op, const Breakable *matrix, float x, float y, float z);
extern void BREAKABLE_EmitSmokeCenter__FPC4VEC3f(const VEC3 *position, float radius);
extern void BREAKABLE_EmitSmokePiece__FPC4VEC3f(const VEC3 *position, float radius);
extern int SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(const SOUND_ASSET_HANDLE *sound, const VEC3 *position, float volume, float pitch, int a, float b, float c, float d);
struct AudioEvent;
extern struct AudioEvent *AudioEvent_Create__FffffPC4VEC3Uib(float a, float b, float c, float d, const VEC3 *position, unsigned int type, int flag);
extern void WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(WorldGrid *grid, int index);
extern void SetVisible__6ApeObjbT1(ApeObj *self, int visible, int recurse);
extern void LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff(LWSHRAPNEL_Trajectory *out, const LWSHRAPNEL_Troupe *troupe, const VEC3 *spread, const MATRIX43 *matrix, float speed, float seed);
extern VEC3 *LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC21LWSHRAPNEL_Trajectory(LWSHRAPNEL_Troupe *troupe, int piece, const MATRIX43 *matrix, float speed, const LWSHRAPNEL_Trajectory *trajectory);
extern const VEC4 *LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef(const LWMODEL_File *file, const ApeGeomDef *geom);
extern int GLOBALVARS_GetBoltMultiplier__Fv(void);
extern void BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(const MATRIX4 *matrix, unsigned int amount);

static __inline__ float Length(const VEC3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ TieGroup *GetGroup(int index)
{
    TieGroup *groups = G_UberBOG->groups;

    return &groups[index];
}

static __inline__ Tie *GetTie(Breakable *breakable)
{
    TieGroup *group = GetGroup(g_breakable.group[breakable->kind]);

    return (Tie *)(group->ties + breakable->tieOffset);
}

static __inline__ void Free(WorldGrid *grid, unsigned short *index)
{
    if (*index != 0xFFFF) {
        WORLDGRID_RemoveBoundedEntry__FP9WorldGridi(grid, *index);
        *index = 0xFFFF;
    }
}

static __inline__ void Release(Tie *tie)
{
    Free(&G_dynaGrid[tie->handle.grid], &tie->handle.index);
}

static __inline__ void Place(MATRIX4 *matrix, const VEC3 *point, Breakable *breakable)
{
    MatrixMul__FP7MATRIX421MatrixOpTranslateEnumPC7MATRIX4fff(matrix, 0, breakable, point->x, point->y, point->z);
}

static __inline__ void Orient(MATRIX43 *matrix, Breakable *breakable, float scale)
{
    MatrixMul__FP8MATRIX4317MatrixOpScaleEnumPC7MATRIX4fff(matrix, 0, breakable, scale, scale, scale);
}

static __inline__ void Aim(LWSHRAPNEL_Troupe *troupe, int index, MATRIX43 *matrix, LWSHRAPNEL_Trajectory *trajectory, float speed, float seed)
{
    LWSHRAPNEL_ComputeTrajectory__FP21LWSHRAPNEL_TrajectoryPC17LWSHRAPNEL_TroupePC4VEC3PC8MATRIX43ff(trajectory, troupe, &troupe->pieces[index].spread, matrix, speed, seed);
}

static __inline__ ShrapnelPiece *GetPiece(int index)
{
    ShrapnelPiece *pieces = g_breakable.troupe.pieces;

    return &pieces[index];
}

int func_L01_03A480(Breakable *breakable)
{
    BreakableKind *kind;
    Tie *tie;
    PieceShape *shape;
    float speed;
    MATRIX4 matrix;
    float whole;

    if (breakable->flags & 1)
        return 1;
    kind = &g_breakable.kinds[breakable->kind];
    tie = GetTie(breakable);
    speed = Length(&breakable->impulse);
    shape = breakable->body->parts[breakable->kind].shape;
    Place(&matrix, &shape->center, breakable);
    BREAKABLE_EmitSmokeCenter__FPC4VEC3f((const VEC3 *)&matrix.row[3], speed * shape->radius);
    SOUND_PlayPositionalSound__FRC18SOUND_ASSET_HANDLEPC4VEC3ffbfff(&kind->sound, &breakable->position, 1.0f, 1.0f, 1, 1.0f, 1.0f, 1.0f);
    AudioEvent_Create__FffffPC4VEC3Uib(D_L01_00293F18.field_00, D_L01_00293F18.field_04, D_L01_00293F18.field_08, D_L01_00293F18.field_0C,
                                       &breakable->position, D_L01_00293F18.type, D_L01_00293F18.field_14);
    if (kind->stateBit >= 0) {
        tie->stateMask = 1 << kind->stateBit;
        breakable->body = &D_L01_0031B630;
    } else {
        tie->flags &= ~1;
        Release(tie);
        if (tie->apeObj != 0)
            SetVisible__6ApeObjbT1(tie->apeObj, 0, 0);
    }
    if (kind->pieceCount != 0) {
        MATRIX43 basis;
        LWSHRAPNEL_Trajectory trajectory;
        int i;
        int end;

        Orient(&basis, breakable, 1.0f / speed);
        i = kind->firstPiece;
        end = i + kind->pieceCount;
        do {
            VEC3 *piece;

            Aim(&g_breakable.troupe, i, &basis, &trajectory, speed, rand());
            piece = LWSHRAPNEL_Emit__FP17LWSHRAPNEL_TroupeiPC8MATRIX43fPC21LWSHRAPNEL_Trajectory(&g_breakable.troupe, i, &basis, speed, &trajectory);
            if (piece != 0)
                BREAKABLE_EmitSmokePiece__FPC4VEC3f(piece, speed * LWMODEL_StaticGetBoundingSphere__FPC12LWMODEL_FilePC10ApeGeomDef((const LWMODEL_File *)GetPiece(i)->model, 0)->w);
            i++;
        } while (i != end);
    }
    g_breakable.boltsPending += g_breakable.boltShare;
    whole = floorf(g_breakable.boltsPending);
    g_breakable.boltsPending -= whole;
    if (whole > 0.0f && D_L01_00253FCC)
        BOLTACTOR_SpewBolts__FPC7MATRIX4Ui(&matrix, (int)whole * GLOBALVARS_GetBoltMultiplier__Fv());
    return 3;
}
