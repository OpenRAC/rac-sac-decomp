/* GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi -- 284 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Throws one piece of the exploding actor as a scaled fragment and sets off a
 * firecracker at a random point around it.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSCORVETTE_Explode__FP17GCSCORVETTE_Actor.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSTRAWLER_Actor {
    char pad_00[0xAC];
    MATRIX43 matrix_AC;         /* 0xAC */
    MATRIX43 matrix_DC;         /* 0xDC */
    char pad_10C[0x2A0 - 0x10C];
    float scale;                  /* 0x2A0 */
} GCSTRAWLER_Actor;

typedef struct Frag {
    char pad_00[0x24];
    VEC3 pos;                     /* 0x24 */
} Frag;

typedef struct Troupe {
    char pad_00[0x68];
} Troupe;

extern VEC3 D_L24_0025C208;
extern int D_L24_0025C218[];
extern Troupe D_L24_003A5084[];

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern Frag *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(Troupe *troupe, const MATRIX43 *m, float scale, int id);
extern void MU_RandPointInSphere__FP4VEC3ff(VEC3 *out, float min, float max);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSTRAWLER_ExplodePiece__FP16GCSTRAWLER_ActorUi(GCSTRAWLER_Actor *self, unsigned int piece)
{
    MATRIX43 m;
    VEC3 offset;
    VEC3 delta;
    VEC3 pos;
    Frag *frag;
    float scale = self->scale;
    float radius;

    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&m, &self->matrix_DC, &self->matrix_AC);
    offset.x = scale * D_L24_0025C208.x;
    offset.y = scale * D_L24_0025C208.y;
    offset.z = scale * D_L24_0025C208.z;
    MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(0, &m, offset.x, offset.y, offset.z);
    radius = scale * scale * 2.0f * 2.0f;
    frag = GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(&D_L24_003A5084[piece], &m, scale, D_L24_0025C218[piece]);
    if (frag) {
        MU_RandPointInSphere__FP4VEC3ff(&delta, 0.0f, radius);
        Add(&pos, &frag->pos, &delta);
        GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &pos);
    }
}
