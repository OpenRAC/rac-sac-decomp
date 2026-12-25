/* SwarmManager_SetBeeHQOnPlayer__FP4Moby -- 44 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Moves the swarm's base to the position of the active player.
 */

typedef struct {
    float x;
    float y;
    float z;
} VEC3;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} Moby;

typedef struct {
    char pad_00[0x30];
    VEC3 pos;                   /* 0x30 */
} PLAYER;

extern PLAYER *g_pActivePlayer;

static __inline__ void CopyVec3(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

void SwarmManager_SetBeeHQOnPlayer__FP4Moby(Moby *self)
{
    CopyVec3(&self->pos, &g_pActivePlayer->pos);
}
