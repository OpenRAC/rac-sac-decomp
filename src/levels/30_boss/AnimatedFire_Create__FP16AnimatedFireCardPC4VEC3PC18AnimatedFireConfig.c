/* AnimatedFire_Create__FP16AnimatedFireCardPC4VEC3PC18AnimatedFireConfig -- 200 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Places a fire card and picks its two random properties from the ranges
 * of the configuration.
 */

typedef struct { float x, y, z; } VEC3;

typedef struct AnimatedFireConfig {
    float min_00; /* 0x00 */
    float max_04; /* 0x04 */
    float min_08; /* 0x08 */
    float max_0C; /* 0x0C */
} AnimatedFireConfig;

typedef struct AnimatedFireCard {
    VEC3 pos;       /* 0x00 */
    float field_0C; /* 0x0C */
    float field_10; /* 0x10 */
} AnimatedFireCard;

extern int rand(void);

static __inline__ float RandomFloat(void)
{
    return rand() * (1.0f / 2147483648.0f);
}

static __inline__ float RandomRange(float min, float max)
{
    float range = max - min;

    return min + range * RandomFloat();
}

void AnimatedFire_Create__FP16AnimatedFireCardPC4VEC3PC18AnimatedFireConfig(AnimatedFireCard *card, const VEC3 *pos, const AnimatedFireConfig *config)
{
    card->field_0C = RandomRange(config->min_00, config->max_04);
    card->field_10 = RandomRange(config->min_08, config->max_0C);
    card->pos.x = pos->x;
    card->pos.y = pos->y;
    card->pos.z = pos->z;
}
