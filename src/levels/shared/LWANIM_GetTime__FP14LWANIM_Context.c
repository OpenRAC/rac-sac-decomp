/* LWANIM_GetTime__FP14LWANIM_Context -- 32 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Returns the current time of the animation a context plays, or zero when it
 * plays none.
 */

typedef struct LWANIM_Player {
    char pad_00[0x30];
    float time;                         /* 0x30 */
} LWANIM_Player;

typedef struct LWANIM_Context {
    struct LWANIM_Instance *instance;   /* 0x00 */
    LWANIM_Player *player;              /* 0x04 */
} LWANIM_Context;

float LWANIM_GetTime__FP14LWANIM_Context(LWANIM_Context *context)
{
    if (context->player == 0) {
        return 0.0f;
    }
    return context->player->time;
}
