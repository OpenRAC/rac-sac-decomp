/* GCSMAXI_Explode__FP13GCSMAXI_Actor -- 324 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the maxi into its fragments and sets off a firecracker near each one.
 *
 * Adapted from rac-sac-decomp src/levels/shared/GCSCORVETTE_Explode__FP17GCSCORVETTE_Actor.c.
 */

typedef struct VEC3 {
    float x, y, z;
} VEC3;

typedef struct MATRIX43 {
    VEC3 row[4];
} MATRIX43;

typedef struct GCSMAXI_Actor {
    char pad_00[0x3C];
    MATRIX43 orient;            /* 0x3C */
    MATRIX43 local;             /* 0x6C */
    char pad_9C[0x230 - 0x9C];
    float scale;                /* 0x230 */
} GCSMAXI_Actor;

typedef struct Frag {
    char pad_00[0x24];
    VEC3 pos;                   /* 0x24 */
} Frag;

typedef struct GCSFRAG_Troupe {
    char pad_00[0x68];
} GCSFRAG_Troupe;

extern VEC3 D_L24_0025B870;
extern int D_L24_0025B880[4];
extern GCSFRAG_Troupe D_L24_003A48B4[4];

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern void MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(int op, MATRIX43 *m, float x, float y, float z);
extern Frag *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(GCSFRAG_Troupe *troupe, const MATRIX43 *m, float scale, int trail);
extern void MU_RandPointInSphere__FP4VEC3ff(VEC3 *out, float minRadius, float maxRadius);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(int id, const VEC3 *pos);

static __inline__ void VEC_Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSMAXI_Explode__FP13GCSMAXI_Actor(GCSMAXI_Actor *self)
{
    MATRIX43 matrix;
    VEC3 center;
    VEC3 offset;
    VEC3 pos;
    Frag *frag;
    unsigned int i;
    float scale;
    float radius;

    scale = self->scale;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&matrix, &self->local, &self->orient);
    center.x = scale * D_L24_0025B870.x;
    center.y = scale * D_L24_0025B870.y;
    center.z = scale * D_L24_0025B870.z;
    MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(0, &matrix, center.x, center.y, center.z);
    radius = scale * scale * 2.0f * 2.0f;
    for (i = 0; i < 4; i++) {
        frag = GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(&D_L24_003A48B4[i], &matrix, scale, D_L24_0025B880[i]);
        if (frag != 0) {
            MU_RandPointInSphere__FP4VEC3ff(&offset, 0.0f, radius);
            VEC_Add(&pos, &frag->pos, &offset);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &pos);
        }
    }
}
