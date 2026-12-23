/* GCSLANCER_Explode__FP15GCSLANCER_Actor -- 356 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Breaks the actor into its fragments and sets off a firecracker near each
 * fragment that has a trail.
 */

typedef struct VEC3 { float x, y, z; } VEC3;
typedef struct QUAT { float x, y, z, w; } QUAT;
typedef struct MATRIX3 { VEC3 row[3]; } MATRIX3;
typedef struct MATRIX43 { MATRIX3 rotation; VEC3 pos; } MATRIX43;

typedef struct GCSLANCER_Type {
    char pad_00[0x14];
    float maxSpeed;                         /* 0x014 */
    float acceleration;                     /* 0x018 */
    char pad_1C[0x0C];
    float engineScale;                      /* 0x028 */
    char pad_2C[0xE0];
    float shieldScale;                      /* 0x10C */
} GCSLANCER_Type;

typedef struct GCSWORLD_Collider { char pad_00[0x74]; } GCSWORLD_Collider;
typedef struct GCSSHIELD_Effect { char pad_00[0x8C]; } GCSSHIELD_Effect;
typedef struct GCSLASER_Instance { char pad_00[0x04]; } GCSLASER_Instance;

typedef struct GCSLANCER_Actor {
    struct GCSLANCER_Actor *next;           /* 0x000 */
    int state;                              /* 0x004 */
    VEC3 direction;                         /* 0x008 */
    float speed;                            /* 0x014 */
    float timer;                            /* 0x018 */
    char pad_01C[0x2C];
    MATRIX43 local;                         /* 0x048 */
    MATRIX43 world;                         /* 0x078 */
    QUAT rotation;                          /* 0x0A8 */
    VEC3 pos;                               /* 0x0B8 */
    unsigned char flags_C4;                 /* 0x0C4 */
    unsigned char flags_C5;                 /* 0x0C5 */
    char pad_0C6[0x136];
    QUAT targetRotation;                    /* 0x1FC */
    float scale;                            /* 0x20C */
    char pad_210[0x04];
    float health;                           /* 0x214 */
    float shield;                           /* 0x218 */
    float armor;                            /* 0x21C */
    float turnSpeed;                        /* 0x220 */
    GCSLANCER_Type *type;                   /* 0x224 */
    GCSWORLD_Collider collider;             /* 0x228 */
    float engine;                           /* 0x29C */
    GCSSHIELD_Effect shieldEffect;          /* 0x2A0 */
    GCSLASER_Instance laser;                /* 0x32C */
} GCSLANCER_Actor;

typedef struct FragType { char pad_00[0x68]; } FragType;

typedef struct Frag {
    MATRIX43 matrix;                        /* 0x00 */
} Frag;

typedef struct FragSet {
    char pad_00[0x34];
    FragType *types;                        /* 0x34 */
    int count;                              /* 0x38 */
} FragSet;

extern FragSet D_L24_003A47C0;
extern int D_L24_0025B718[];

extern void Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(MATRIX3 *m, const QUAT *q);
extern void MatrixMul__FP8MATRIX43PC8MATRIX43T1(MATRIX43 *out, const MATRIX43 *a, const MATRIX43 *b);
extern Frag *GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(FragType *type, const MATRIX43 *m, float scale, int trail);
extern void MU_RandPointInSphere__FP4VEC3ff(VEC3 *out, float min, float max);
extern void GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(unsigned int id, const VEC3 *pos);

static __inline__ void Add(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

void GCSLANCER_Explode__FP15GCSLANCER_Actor(GCSLANCER_Actor *actor)
{
    MATRIX43 matrix;
    MATRIX43 world;
    float scale = actor->scale;
    float radius;
    int count;
    int i;

    Quat_ConvertToMatrix__FP7MATRIX3PC4QUAT(&matrix.rotation, &actor->rotation);
    matrix.pos = actor->pos;
    MatrixMul__FP8MATRIX43PC8MATRIX43T1(&world, &actor->local, &matrix);

    radius = scale * scale * 5.0f * 5.0f;
    count = D_L24_003A47C0.count;
    for (i = 0; i < count; i++) {
        Frag *frag = GCSFRAG_Emit__FP14GCSFRAG_TroupePC8MATRIX43f36GCS_FIRECRACKER_SortedTrailBuiltinID(&D_L24_003A47C0.types[i], &world, scale, D_L24_0025B718[i]);

        if (frag != 0 && D_L24_0025B718[i] != -1) {
            VEC3 offset;
            VEC3 pos;

            MU_RandPointInSphere__FP4VEC3ff(&offset, 0.0f, radius);
            Add(&pos, &frag->matrix.pos, &offset);
            GCS_FIRECRACKER_Emit__F31GCS_FIRECRACKER_SortedBuiltinIDPC4VEC3(0, &pos);
        }
    }
}
