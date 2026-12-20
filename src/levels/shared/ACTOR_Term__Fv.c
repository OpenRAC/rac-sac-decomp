/* ACTOR_Term__Fv -- 64 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Frees the actor system's two memory blocks and clears the block pointer.
 */

typedef struct ACTOR_Globals {
    char pad_00[0x8];
    void *block;                /* 0x08 */
    char pad_0C[0x8];
    void *buffer;               /* 0x14 */
} ACTOR_Globals;

extern ACTOR_Globals D_L01_0031F560;
extern void _Free__6ApeMemPv10ApeMemPool(void *, int);

void ACTOR_Term__Fv(void)
{
    ACTOR_Globals *g = &D_L01_0031F560;
    _Free__6ApeMemPv10ApeMemPool(g->buffer, 0);
    _Free__6ApeMemPv10ApeMemPool(g->block, 0);
    g->block = 0;
}
