/* LASERBOLTBASE_Translate__FPC4VEC3 -- 204 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every live bolt of every group by the given offset.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct ACTOR_Type {
    unsigned int actorOffset;               /* 0x00 */
    unsigned int actorSize;                 /* 0x04 */
} ACTOR_Type;

typedef struct LASERBOLTBASE_Actor {
    char pad_00[0x10];
    VEC3 pos;                               /* 0x10 */
    char pad_1C[0x18];
} LASERBOLTBASE_Actor;

/* A block of consecutive actors. */
typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    LASERBOLTBASE_Actor *actors;            /* 0x0C */
    int count;                              /* 0x10 */
} ActorBlock;

typedef struct LASERBOLTBASE_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
    char pad_0C[8];
    const ACTOR_Type *type;                 /* 0x14 */
} LASERBOLTBASE_Troupe;

typedef struct TroupeCount {
    int value;                              /* 0x00 */
} TroupeCount;

extern TroupeCount D_L01_0026CD60;              /* number of live troupes */
extern LASERBOLTBASE_Troupe *D_L01_003B2C88[];  /* the live troupes */

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void LASERBOLTBASE_Translate__FPC4VEC3(const VEC3 *offset)
{
    int i;

    for (i = 0; i < D_L01_0026CD60.value; i++) {
        LASERBOLTBASE_Troupe *troupe = D_L01_003B2C88[i];
        unsigned int size = troupe->type->actorSize;
        ActorBlock *block;

        for (block = troupe->blocks; block != 0; block = block->next) {
            LASERBOLTBASE_Actor *actor = block->actors;
            LASERBOLTBASE_Actor *end = actor + block->count;

            for (; actor != end; actor = (LASERBOLTBASE_Actor *)((char *)actor + size)) {
                AddTo(&actor->pos, offset);
            }
        }
    }
}
