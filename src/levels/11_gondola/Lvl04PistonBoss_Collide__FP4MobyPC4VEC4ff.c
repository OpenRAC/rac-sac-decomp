/* Lvl04PistonBoss_Collide__FP4MobyPC4VEC4ff -- 1364 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Keeps the player out of the front of the piston boss: pushes him away from the point
 * of contact, damages and shocks him, and returns 1 when they touch.
 */

typedef struct VEC3 {
    float x;
    float y;
    float z;
} VEC3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;                     /* 0x00 */
    VEC4 up;                        /* 0x10 */
    VEC4 forward;                   /* 0x20 */
    VEC4 pos;                       /* 0x30 */
} MATRIX4;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

struct MobyCollPrim;

typedef struct CollisionPrims {
    unsigned char count;            /* 0x00 */
    char pad_01[0x3];
    const struct MobyCollPrim *prims; /* 0x04 */
} CollisionPrims;

typedef struct MobyForm {
    char pad_00[0x10];
    CollisionPrims *collision;      /* 0x10 */
    char pad_14[0x20];
} MobyForm;

typedef struct MobyType {
    char pad_00[0x4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    MATRIX4 matrix;                 /* 0x00 */
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct PLAYER {
    MATRIX4 matrix;                 /* 0x000 */
    char pad_040[0x220];
    Moby *moby;                     /* 0x260 */
    char pad_264[0x28];
    int field_28C;                  /* 0x28C */
} PLAYER;

struct MobyShockedConfig;

extern PLAYER *g_pActivePlayer;
extern const struct MobyShockedConfig D_L11_002C61C8;

extern float sqrtf(float x);
extern unsigned char CLANK_IsOnGround__FP6PLAYER(PLAYER *player);
extern void CLANK_GetCollisionSphere__FP5CLANKP6Sphere(PLAYER *player, Sphere *sphere);
extern int MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(float *depth, VEC3 *point, VEC3 *normal, const VEC3 *center, float radius, const struct MobyCollPrim *prims, int count, const MATRIX4 *matrix);
extern int PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(float damage, int type, int strength, const VEC4 *pos, const VEC4 *direction, Moby *source, int flag);
extern void MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(Moby *moby, const struct MobyShockedConfig *config, float damage, unsigned int flags, struct PLAYER *player, int strength, Moby *source, int sound);

static __inline__ void Subtract(VEC3 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Subtract3(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void Scale(VEC3 *out, const VEC4 *in, float scale)
{
    out->x = scale * in->x;
    out->y = scale * in->y;
    out->z = scale * in->z;
}

static __inline__ float Dot(const VEC3 *a, const VEC3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ void Along(VEC3 *out, const VEC4 *start, const VEC3 *direction, float distance)
{
    out->x = start->x + direction->x * distance;
    out->y = start->y + direction->y * distance;
    out->z = start->z + direction->z * distance;
}

static __inline__ void NormalizeFlat(VEC3 *v)
{
    float scale = v->x * v->x + v->z * v->z;

    if (scale < 9.5367431640625e-07f)
        return;
    scale = 1.0f / sqrtf(scale);
    v->x = scale * v->x;
    v->z = scale * v->z;
}

static __inline__ void AddScaled(VEC4 *v, const VEC3 *add, float scale)
{
    v->x += add->x * scale;
    v->y += add->y * scale;
    v->z += add->z * scale;
}

static __inline__ void Copy3(VEC4 *out, const VEC4 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

int Lvl04PistonBoss_Collide__FP4MobyPC4VEC4ff(Moby *self, const VEC4 *direction, float damage, float radius)
{
    PLAYER *player = g_pActivePlayer;
    VEC3 offset;
    VEC3 front;
    VEC3 contact;
    VEC3 hitPoint;
    VEC3 hitNormal;
    float distance;

    Subtract(&offset, &player->matrix.pos, &self->matrix.pos);
    Scale(&front, &self->matrix.forward, 1.0f / Length(&self->matrix.forward));
    distance = Dot(&offset, &front);
    if (distance > 0.0f)
        return 0;
    Along(&contact, &self->matrix.pos, &front, distance);

    if (!CLANK_IsOnGround__FP6PLAYER(player)) {
        {
            Sphere sphere;
            VEC3 away;
            float reach;
            float height;
            float len2;
            float length;
            float push;

            CLANK_GetCollisionSphere__FP5CLANKP6Sphere(player, &sphere);
            height = sphere.center.y - player->matrix.pos.y;
            Subtract3(&away, &sphere.center, &contact);
            reach = height + radius * 1.3f;
            len2 = Dot(&away, &away);
            if (len2 > reach * reach)
                return 0;
            length = sqrtf(len2);
            if (away.y < 0.0f) {
                away.y = 0.0f;
                NormalizeFlat(&away);
            }
            push = reach / length - 1.0f;
            AddScaled(&player->matrix.pos, &away, push);
            Copy3(&player->moby->matrix.pos, &player->matrix.pos);
            if (damage > 0.0f && player->matrix.pos.y <= self->matrix.pos.y) {
                VEC4 hitPos;

                hitPos.x = contact.x;
                hitPos.y = contact.y;
                hitPos.z = contact.z;
                hitPos.w = 1.0f;
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(damage, 2, 0, &hitPos, 0, self, 0);
                MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
                    player->moby, &D_L11_002C61C8, 0.0f, 0, player, 2, 0, 1);
            }
            return 1;
        }
    } else if (offset.y < 0.0f) {
        Moby *body = player->moby;
        CollisionPrims *collision = body->type->forms[body->form].collision;
        float reach = radius * 1.3f;
        float depth;
        unsigned char touches;

        touches = MOBYCOLL_IntersectSphereWithPrims__FPfP4VEC3T1PC4VEC3fPC12MobyCollPrimiPC7MATRIX4(
                &depth, &hitPoint, &hitNormal, &contact, reach, collision->prims, collision->count, &body->matrix);
        if (touches) {
            float side = offset.x * direction->x + offset.z * direction->z;
            float sign = 1.0f;
            float overlap;
            float push;

            if (side < 0.0f) {
                side = -side;
                sign = -1.0f;
            }
            overlap = reach + 0.4f - side;
            push = overlap * sign / radius;
            AddScaled(&player->matrix.pos, (const VEC3 *)direction, push);
            Copy3(&player->moby->matrix.pos, &player->matrix.pos);
            if (damage > 0.0f) {
                VEC4 hitPos;

                hitPos.x = contact.x;
                hitPos.y = contact.y;
                hitPos.z = contact.z;
                hitPos.w = 1.0f;
                if (player->field_28C != 0)
                    damage = 0.0f;
                player->field_28C = 0;
                PLAYER_Damage__Ff14MobyDamageType18MobyDamageStrengthPC4VEC4T3P4Mobyb(damage, 2, 2, &hitPos, 0, self, 0);
                MobyShocked_Spawn__FP4MobyPC17MobyShockedConfigfUiP6PLAYER18MobyDamageStrengthT0b(
                    player->moby, &D_L11_002C61C8, 0.0f, 0, player, 2, 0, 1);
            }
            return 1;
        }
    }
    return 0;
}
