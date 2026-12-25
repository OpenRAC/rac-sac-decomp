/* CanActivate__19ArenaMeleeEtiquette -- 36 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Tells whether the enemy has a controller and a valid place in it.
 */

typedef struct Moby Moby;

typedef struct ArenaMeleeEtiquette {
    char pad_00[0x50];
    Moby *controller;               /* 0x50 */
    unsigned int enemyIndex;        /* 0x54 */
} ArenaMeleeEtiquette;

typedef struct Bool {
    unsigned char value;            /* 0x00 */
} Bool;

static __inline__ Bool HasPlace(const ArenaMeleeEtiquette *self)
{
    Bool result;

    result.value = self->controller != 0 && self->enemyIndex != 0xFF;
    return result;
}

int CanActivate__19ArenaMeleeEtiquette(ArenaMeleeEtiquette *self)
{
    return HasPlace(self).value;
}
