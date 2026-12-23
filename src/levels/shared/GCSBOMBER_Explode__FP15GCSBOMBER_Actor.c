/* GCSBOMBER_Explode__FP15GCSBOMBER_Actor -- 312 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Emits every fragment of the bomber at its current transform, with a
 * firecracker burst near each fragment that has a trail.
 */

typedef struct { float x, y, z; } V3;
typedef struct { V3 row[4]; } M;

typedef struct {
    char pad_00[0x60];
    M orient_60;
    M local_90;
    char pad_C0[0x228 - 0xC0];
    float scale_228;
} GCSBOMBER_Actor;

typedef struct { char pad_00[0x24]; V3 pos_24; } Frag;
typedef struct { char pad_00[0x68]; } Troupe;

typedef struct {
    char pad_00[0x34];
    Troupe *frags;              /* 0x34 */
    int fragCount;              /* 0x38 */
} BomberTroupe;

extern BomberTroupe D_L24_003A4370;
extern int D_L24_0025AED8[];

extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(M *out, const M *a, const M *b);
extern Frag *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(Troupe *t, M *m, float scale, int id);
extern void MU_RandPointInSphere__FP4VEC3ff(V3 *out, float a, float b);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const V3 *pos);

static __inline__ void vadd(V3 *out, const V3 *a, const V3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSBOMBER_Explode__FP15GCSBOMBER_Actor(GCSBOMBER_Actor *self)
{
    M m;
    V3 d;
    V3 p;
    Frag *r;
    int i;
    int n;
    float s;
    float s2;

    s = self->scale_228;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&m, &self->local_90, &self->orient_60);
    s2 = s * s * 5.0f * 5.0f;
    n = D_L24_003A4370.fragCount;
    for (i = 0; i < n; i++) {
        r = GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(&D_L24_003A4370.frags[i], &m, s, D_L24_0025AED8[i]);
        if (r != 0 && D_L24_0025AED8[i] != -1) {
            MU_RandPointInSphere__FP4VEC3ff(&d, 0.0f, s2);
            vadd(&p, &r->pos_24, &d);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &p);
        }
    }
}
