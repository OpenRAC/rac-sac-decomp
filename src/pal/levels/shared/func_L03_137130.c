/* func_L03_137130 -- 1224 bytes.
 *
 * One source for every placement of this function in the European level modules;
 * the placements are listed in config/versions/pal/levels/placements.tsv.
 *
 * Checks what the player hits while grinding from the last position to the current one: closed
 * gates stop the player and bombs explode. Both take away health and cannot hurt again for 50
 * updates. The objects found near the way ignore the world collision check of the rail.
 */

typedef struct VEC3 { float x, y, z; } VEC3;

typedef struct Sphere {
    VEC3 center;                    /* 0x00 */
    float radius;                   /* 0x0C */
} Sphere;

typedef struct MobyForm {
    char pad_00[0x14];
    const void *mesh;               /* 0x14 */
    char pad_18[0x1C];
} MobyForm;

typedef struct MobyType {
    char pad_00[4];
    MobyForm *forms;                /* 0x04 */
} MobyType;

typedef struct Moby {
    char pad_00[0x40];
    MobyType *type;                 /* 0x40 */
    unsigned char form;             /* 0x44 */
} Moby;

typedef struct GrindParams {
    char pad_00[0x7C];
    float bombDamage;               /* 0x7C */
    float gateDamage;               /* 0x80 */
} GrindParams;

typedef struct GrindConfig {
    char pad_00[0x54];
    const GrindParams *params;      /* 0x54 */
} GrindConfig;

typedef struct PLAYER {
    char pad_000[0x30];
    VEC3 pos;                       /* 0x030 */
    char pad_03C[0x224];
    Moby *moby;                     /* 0x260 */
    char pad_264[0xAB4];
    GrindConfig *config;            /* 0xD18 */
    char pad_D1C[0x30];
    float bombTimer;                /* 0xD4C */
    float gateTimer;                /* 0xD50 */
    char pad_D54[0xC];
    Moby *lastGate;                 /* 0xD60 */
} PLAYER;

typedef struct HitPoints {
    float current;                  /* 0x00 */
    float maximum;                  /* 0x04 */
} HitPoints;

typedef struct Obstacles {
    Moby *gates[8];                 /* 0x00 */
    int gateCount;                  /* 0x20 */
    Moby *switches[16];             /* 0x24 */
    int switchCount;                /* 0x64 */
    Moby *bombs[32];                /* 0x68 */
    int bombCount;                  /* 0xE8 */
} Obstacles;

extern const VEC3 G_UpVector;
extern float sqrtf(float x);
extern float ceilf(float x);
extern HitPoints PLAYER_GetHitPoints__FPC6PLAYER(const PLAYER *player);
extern const VEC3 *GrindrailGate_GetCollisionVertexBuffer__Fv(void);

extern int COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC7MATRIX4T2(
    float *t0, float *t1, VEC3 *point, const VEC3 *start, const VEC3 *direction, float length, float radius,
    const void *mesh, const void *matrix, const VEC3 *vertices);

extern int IntersectSphereWithCapsule__FPfPC4VEC3fT1T1ff(float *t, const VEC3 *center, float radius, const VEC3 *start,
                                                         const VEC3 *direction, float length, float capsuleRadius);

extern void GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(Moby *moby, int sound);
extern void GrindrailGate_Converge__FP4MobyPC4VEC3(Moby *gate, const VEC3 *position);
extern void GrindrailGate_EmitShock__FPC4VEC3(const VEC3 *position);
extern void GrindrailBomb_GetCollisionSphere__FP6SpherePC4Moby(Sphere *sphere, const Moby *bomb);
extern void GrindrailBomb_Explode__FP4Moby(Moby *bomb);
extern void func_L03_1369A0(Obstacles *obstacles, const VEC3 *center, float radius);
extern void func_L03_136960(PLAYER *player, float damage);
extern void func_L03_136BE8(PLAYER *player, void *path);
extern void func_L03_136AD0(PLAYER *player, void *path, float distance);
extern void func_L03_137038(Obstacles *obstacles, int keep, int set);
extern void func_L03_136CB0(PLAYER *player, const VEC3 *move, void *path);

static __inline__ void Copy(VEC3 *out, const VEC3 *in)
{
    out->x = in->x;
    out->y = in->y;
    out->z = in->z;
}

static __inline__ void Sub(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

/* Gives the direction of a vector, or a fallback for a very short one, and returns its length. */
static __inline__ float GetDirection(VEC3 *out, const VEC3 *in, const VEC3 *fallback)
{
    float lengthSquared = in->x * in->x + in->y * in->y + in->z * in->z;

    if (lengthSquared < 1.0f / 1048576.0f) {
        Copy(out, fallback);
        return 0.0f;
    } else {
        float length = sqrtf(lengthSquared);
        float scale = 1.0f / length;

        out->x = scale * in->x;
        out->y = scale * in->y;
        out->z = scale * in->z;
        return length;
    }
}

static __inline__ void AddScaled(VEC3 *out, const VEC3 *a, const VEC3 *b, float scale)
{
    out->x = a->x + b->x * scale;
    out->y = a->y + b->y * scale;
    out->z = a->z + b->z * scale;
}

static __inline__ void Middle(VEC3 *out, const VEC3 *a, const VEC3 *b)
{
    float x = a->x + b->x;
    float y = a->y + b->y;
    float z = a->z + b->z;

    out->x = x * 0.5f;
    out->y = y * 0.5f;
    out->z = z * 0.5f;
}

static __inline__ float GetMaximumHitPoints(const PLAYER *player)
{
    return PLAYER_GetHitPoints__FPC6PLAYER(player).maximum;
}

void func_L03_137130(PLAYER *self, const VEC3 *move, void *path)
{
    VEC3 start;
    VEC3 direction;
    VEC3 middle;
    Obstacles obstacles;
    float length;

    Sub(&start, &self->pos, move);
    length = GetDirection(&direction, move, &G_UpVector);
    Middle(&middle, &start, &self->pos);
    func_L03_1369A0(&obstacles, &middle, length * 0.5f + 0.4f);
    if (self->gateTimer <= 0.0f) {
        Moby **entry = obstacles.gates;
        Moby **end = &obstacles.gates[obstacles.gateCount];

        for (; entry != end; entry++) {
            Moby *gate = *entry;
            const void *mesh = gate->type->forms[gate->form].mesh;
            const VEC3 *vertices = GrindrailGate_GetCollisionVertexBuffer__Fv();
            VEC3 point;
            float t0;
            float t1;

            if (COL_IntersectCapsuleWithMesh__FPfT0P4VEC3PC4VEC3T3ffPC13CollisionMeshPC7MATRIX4T2(
                    &t0, &t1, &point, &start, &direction, length, 0.4f, mesh, gate, vertices)) {
                const GrindParams *params;

                GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 3);
                GrindrailController_PlaySound__FP4Moby17Grindrail_SoundID(self->moby, 5);
                params = self->config->params;
                func_L03_136960(self, (int) ceilf(params->gateDamage * GetMaximumHitPoints(self)));
                {
                    VEC3 shock;

                    shock.x = self->pos.x;
                    shock.y = self->pos.y + 0.75f;
                    shock.z = self->pos.z;
                    self->lastGate = gate;
                    GrindrailGate_Converge__FP4MobyPC4VEC3(gate, &shock);
                    GrindrailGate_EmitShock__FPC4VEC3(&shock);
                }
                self->gateTimer = 50.0f;
                func_L03_136BE8(self, path);
            }
        }
    } else {
        self->gateTimer -= 1.0f;
    }
    if (self->bombTimer <= 0.0f) {
        Moby **entry = obstacles.bombs;
        Moby **end = entry + obstacles.bombCount;

        for (; entry != end; entry++) {
            Moby *bomb = *entry;
            Sphere sphere;
            float t;

            GrindrailBomb_GetCollisionSphere__FP6SpherePC4Moby(&sphere, bomb);
            if (IntersectSphereWithCapsule__FPfPC4VEC3fT1T1ff(&t, &sphere.center, sphere.radius, &start, &direction, length, 0.4f)) {
                const GrindParams *params;

                AddScaled(&self->pos, &start, &direction, t);
                func_L03_136AD0(self, path, length);
                params = self->config->params;
                func_L03_136960(self, (int) ceilf(params->bombDamage * GetMaximumHitPoints(self)));
                self->bombTimer = 50.0f;
                GrindrailBomb_Explode__FP4Moby(bomb);
            }
        }
    } else {
        self->bombTimer -= 1.0f;
    }
    func_L03_137038(&obstacles, -1, 8);
    func_L03_136CB0(self, move, path);
    func_L03_137038(&obstacles, -9, 0);
}
