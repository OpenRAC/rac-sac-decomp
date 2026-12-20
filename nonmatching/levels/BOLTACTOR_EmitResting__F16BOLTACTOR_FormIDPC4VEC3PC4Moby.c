/* BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby -- 468 bytes. LEVEL1.REL 0x0BD970 (20 placements).
 *
 * Not a match under AGENTS.md. Profile divpad:-O2 -G0. This form links
 * exactly at every placement, but only through a construct the rules do not
 * accept: code-generation steering (integer address arithmetic instead of
 * an array element):: 'addr = form * sizeof(FormInfo); addr +=
 * (int)D_L01_002AAAA8;' then '((FormInfo *)addr)->bolts' (int local holding
 * an address, pointer cast twice). Without it: LEVEL1.REL 0x0BD970 DIFF
 * 468: first difference at body byte 0x5D, 2 word(s) differ.
 *
 * Allocates a bolt actor of the given form at a position, optionally
 * attached to a parent moby, and starts its resting state with a random
 * heading. If no actor could be allocated, the form's bolt value is granted
 * to the player directly.
 *
 * Adapted from OpenRAC/rac5-sm-decomp
 * src/levels/01_pokitaru/LEVEL_01_154620.c.
 *
 * Reopen with a source form that links exactly without that construct (see
 * the attempts described above).
 */
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x16];
    short form;         /* 0x16 */
    char pad_18[0x24];
    VEC3 pos;           /* 0x3C */
    int w_48;           /* 0x48 */
    char w_4C;          /* 0x4C */
    char pad_4D[3];
    void *parent;       /* 0x50 */
    VEC3 local;         /* 0x54 */
} Actor;

typedef struct {
    int model;          /* 0x00 */
    int bolts;          /* 0x04 */
    char pad_08[0x24];
} FormInfo;

extern char D_L01_003AAD9C[];
extern FormInfo D_L01_002AAAA8[];
extern VEC3 G_UpVector;
extern VEC3 G_LeftVector;

extern Actor *ACTOR_Emit__FPiP12ACTOR_Troupei(int *ok, char *troupe, int n);
extern int GLOBALVARS_IsInReplayMode__Fv(void);
extern void PLAYER_GrantBolts__Fi(int n);
extern void LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(Actor *a, void *def);
extern void VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(VEC3 *out, void *m, const VEC3 *v, int hint);
extern void BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3(Actor *a, float s, float c, const VEC3 *up, const VEC3 *left);

static __inline__ float RandRange(float lo, float hi)
{
    float d;

    d = hi - lo;
    return (float)rand() * 4.656613e-10f * d + lo;
}

void BOLTACTOR_EmitResting__F16BOLTACTOR_FormIDPC4VEC3PC4Moby(int form, const VEC3 *pos, void *parent)
{
    int ok[4];
    Actor *a;
    int addr;
    int n;
    float ang;
    float c;
    float s;

    a = ACTOR_Emit__FPiP12ACTOR_Troupei(ok, D_L01_003AAD9C, 1);
    if (ok[0] == 0) {
        addr = form * sizeof(FormInfo);
        addr += (int)D_L01_002AAAA8;
        if (GLOBALVARS_IsInReplayMode__Fv() != 0) {
            n = ((FormInfo *)addr)->bolts << 2;
        } else {
            n = ((FormInfo *)addr)->bolts;
        }
        PLAYER_GrantBolts__Fi(n);
    } else {
        LWMODEL_FileCreate__FP12LWMODEL_FilePC10ApeGeomDef(a, *(void **)(D_L01_003AAD9C + D_L01_002AAAA8[form].model * 4 - 0xC));
        a->form = form;
        a->w_48 = 0;
        a->pos = *pos;
        a->w_4C = 0;
        a->parent = parent;
        if (parent != 0) {
            VEC_MulInvertMat4x3Vec3__FP4VEC3PC7MATRIX4PC4VEC325HintUniformOrthogonalEnum(&a->local, parent, pos, 0);
        }
        ang = RandRange(-3.1415927f, 3.1415927f);
        c = cosf(ang);
        s = sqrtf(1.0f - c * c);
        if (ang < 0.0f) {
            s = -s;
        }
        BOLTACTOR_StateRestEnter__FP15BOLTACTOR_ActorffPC4VEC3T3(a, s, c, &G_UpVector, &G_LeftVector);
    }
}
