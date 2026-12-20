/* GCSCORVETTE_Explode__FP17GCSCORVETTE_Actor -- 348 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Builds the actor's transform, spawns nine scaled fragment effects from a
 * table with a firecracker burst at each, then resets the actor state.
 *
 * Adapted from rac5-sm-decomp src/levels/15_giant_clank_metalis/LEVEL_15_105798.c.
 */

typedef struct { float x, y, z; } V3;
typedef struct { float f[12]; } M;

typedef struct {
    char pad_00[9];
    char flag_09;
    char pad_0A[0x3C - 0x0A];
    V3 pos_3C;
    char pad_48[0x6C - 0x48];
    V3 rot_6C;
    char pad_78[0x260 - 0x78];
    float scale_260;
    int state_264;
} GCSCORVETTE_Actor;

typedef struct { char pad_00[0x24]; V3 pos_24; } Frag;
typedef struct { char pad_00[0x68]; } Troupe;

extern V3 D_L24_0025AF88;
extern int D_L24_0025AFA0[9];
extern Troupe D_L24_003A43F8[9];

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(M *out, const V3 *a, const V3 *b);
extern void MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(int op, M *m, float x, float y, float z);
extern Frag *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(Troupe *t, M *m, float scale, int id);
extern void MU_RandPointInSphere__FP4VEC3ff(V3 *out, float a, float b);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const V3 *pos);

static __inline__ void vadd(V3 *out, const V3 *a, const V3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSCORVETTE_Explode__FP17GCSCORVETTE_Actor(GCSCORVETTE_Actor *self)
{
    M m;
    V3 t;
    V3 d;
    V3 p;
    Frag *r;
    unsigned i;
    float s;
    float s2;

    s = self->scale_260;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&m, &self->rot_6C, &self->pos_3C);
    t.x = s * D_L24_0025AF88.x;
    t.y = s * D_L24_0025AF88.y;
    t.z = s * D_L24_0025AF88.z;
    MatrixMulAssign__F21MatrixOpTranslateEnumP8MATRIX43fff(0, &m, t.x, t.y, t.z);
    s2 = s * 4.0f * 4.0f;
    for (i = 0; i < 9; i++) {
        r = GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(&D_L24_003A43F8[i], &m, s, D_L24_0025AFA0[i]);
        if (r) {
            MU_RandPointInSphere__FP4VEC3ff(&d, 0.0f, s2);
            vadd(&p, &r->pos_24, &d);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(1, &p);
        }
    }
    self->state_264 = 0;
    self->flag_09 = 1;
}
