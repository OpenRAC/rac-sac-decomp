/* SetTint__25AglPostProcScreenWarpBaseRC7ApeRGBA -- 76 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Sets the tint of the screen warp, going through the packed ARGB form.
 */

typedef struct ApeRGBA {
    unsigned char r;            /* 0x0 */
    unsigned char g;            /* 0x1 */
    unsigned char b;            /* 0x2 */
    unsigned char a;            /* 0x3 */
} ApeRGBA;

typedef struct AglPostProcScreenWarpBase {
    char pad_00[0x1668];
    ApeRGBA tint;               /* 0x1668 */
} AglPostProcScreenWarpBase;

static __inline__ unsigned int ToARGB(const ApeRGBA *c)
{
    unsigned int argb = c->r << 16;

    argb |= c->g << 8;
    argb |= c->b;
    argb |= c->a << 24;
    return argb;
}

static __inline__ void FromARGB(ApeRGBA *c, unsigned int argb)
{
    c->g = argb >> 8;
    c->b = argb;
    c->r = argb >> 16;
    c->a = argb >> 24;
}

void SetTint__25AglPostProcScreenWarpBaseRC7ApeRGBA(AglPostProcScreenWarpBase *self, const ApeRGBA *tint)
{
    FromARGB(&self->tint, ToARGB(tint));
}
