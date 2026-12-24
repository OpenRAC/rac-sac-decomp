/* LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3 -- 120 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves every live piece of a shrapnel troupe by the given offset.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct LWSHRAPNEL_Actor {
    char pad_00[0x24];
    VEC3 pos;                               /* 0x24 */
    char pad_30[0x54];
} LWSHRAPNEL_Actor;

/* A block of consecutive actors. */
typedef struct ActorBlock {
    struct ActorBlock *next;                /* 0x00 */
    char pad_04[8];
    LWSHRAPNEL_Actor *actors;               /* 0x0C */
    int count;                              /* 0x10 */
} ActorBlock;

typedef struct LWSHRAPNEL_Troupe {
    char pad_00[8];
    ActorBlock *blocks;                     /* 0x08 */
} LWSHRAPNEL_Troupe;

static __inline__ void AddTo(VEC3 *v, const VEC3 *offset)
{
    v->x += offset->x;
    v->y += offset->y;
    v->z += offset->z;
}

void LWSHRAPNEL_Translate__FP17LWSHRAPNEL_TroupePC4VEC3(LWSHRAPNEL_Troupe *troupe, const VEC3 *offset)
{
    ActorBlock *block;

    for (block = troupe->blocks; block != 0; block = block->next) {
        LWSHRAPNEL_Actor *actor;
        LWSHRAPNEL_Actor *end;

        if (block->count == 0) {
            return;
        }
        actor = block->actors;
        end = actor + block->count;
        do {
            AddTo(&actor->pos, offset);
            actor++;
        } while (actor != end);
    }
}
