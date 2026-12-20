/* GCP_Stop__FP6PLAYER -- 84 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Resets the player's position and the related float state to the zero
 * vector and clears the two integer flags.
 */

struct Vec3 {
    float x, y, z;
};

struct Player {
    char pad00[0xAC];           /* 0x00 */
    struct Vec3 position;       /* 0xAC */
    char pad_B8[0xB50 - 0xB8];  /* 0xB8 */
    float f_B50;                /* 0xB50 */
    float f_B54;                /* 0xB54 */
    int f_B58;                  /* 0xB58 */
    float f_B5C;                /* 0xB5C */
    float f_B60;                /* 0xB60 */
    char pad_B64[0xB70 - 0xB64]; /* 0xB64 */
    int f_B70;                  /* 0xB70 */
    int f_B74;                  /* 0xB74 */
};

extern struct Vec3 g_zeroVec3;

static __inline__ void CopyVec3(struct Vec3 *d, const struct Vec3 *s)
{
    d->x = s->x;
    d->y = s->y;
    d->z = s->z;
}

void GCP_Stop__FP6PLAYER(struct Player *self)
{
    self->f_B70 = 0;
    self->f_B74 = 0;
    CopyVec3(&self->position, &g_zeroVec3);
    self->f_B50 = g_zeroVec3.x;
    self->f_B54 = g_zeroVec3.z;
    self->f_B5C = g_zeroVec3.x;
    self->f_B60 = g_zeroVec3.z;
    self->f_B58 = 0;
}
