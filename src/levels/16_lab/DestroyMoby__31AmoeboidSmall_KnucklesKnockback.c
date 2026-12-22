/* DestroyMoby__31AmoeboidSmall_KnucklesKnockback -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Forwards the destroy call to the small amoeba's own handler.
 *
 * Adapted from src/levels/10_carnival/GetDesiredState__17KingpinState_Idle.c
 * of this repository: the two bodies are identical byte for byte, and
 * the retail symbol, the retail callee and the retail globals are kept.
 */

extern int AmoeboidSmall_Explode__FP4Moby(int);

int DestroyMoby__31AmoeboidSmall_KnucklesKnockback(int argument1)
{
    return AmoeboidSmall_Explode__FP4Moby(*(int *)(*(int *)(argument1 + 4) + 0x10));
}
