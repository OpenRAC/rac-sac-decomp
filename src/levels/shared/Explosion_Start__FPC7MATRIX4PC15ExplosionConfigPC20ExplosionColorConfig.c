/* Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig -- 5244 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Starts an explosion at the place of a matrix: smoke, a larger second smoke
 * layer, flashes, sparks and rising dust, each at its own interval of passes,
 * and one glare a quarter of the way to the camera. When the place is outside
 * the view of the camera, one pass is made and the glare is left out.
 * The retail code adds a zero lower bound to the random spin of the smoke, a
 * redundant addition that is kept here. It also tests twice whether the camera
 * has been updated, once to see that there is a matrix and once to take it.
 * Ported from OpenRAC/rac5-sm-decomp src/levels/02_ryllus/LEVEL_02_077AA0.c.
 */
typedef struct Vec3 {
    float x;
    float y;
    float z;
} Vec3;

typedef struct VEC4 {
    float x;
    float y;
    float z;
    float w;
} VEC4;

typedef struct MATRIX4 {
    VEC4 right;
    VEC4 up;
    VEC4 forward;
    VEC4 position;
} MATRIX4;

typedef struct ExplosionConfig {
    float speed_min_00;
    float speed_max_04;
    float smoke_size_min_08;
    float smoke_size_max_0C;
    float smoke_drag_10;
    float smoke_gravity_14;
    float smoke_life_min_18;
    float smoke_life_max_1C;
    float smoke_fade_20;
    unsigned int smoke_interval_24;
    unsigned char smoke_on_28;
    char pad_29[3];
    float flash_size_min_2C;
    float flash_size_max_30;
    float flash_life_34;
    float flash_fade_38;
    float flash_radius_3C;
    float flash_drag_40;
    unsigned int flash_interval_44;
    unsigned char flash_on_48;
    unsigned char flash_delay_49;
    char pad_4A[2];
    float trail_speed_4C;
    float trail_distance_50;
    float trail_width_54;
    float trail_lifetime_58;
    unsigned int trail_interval_5C;
    unsigned char trail_on_60;
    char pad_61[3];
    float dust_rise_min_64;
    float dust_rise_max_68;
    float dust_size_6C;
    float dust_life_70;
    float dust_fade_74;
    unsigned int dust_color_78;
    unsigned int dust_interval_7C;
    unsigned char dust_on_80;
    char pad_81[3];
    float glare_size_84;
    float glare_growth_88;
    float glare_life_8C;
    float glare_fade_90;
    unsigned char glare_on_94;
    char pad_95[3];
    unsigned int count_98;
    unsigned char trail_flag_9C;
} ExplosionConfig;

typedef struct ExplosionColorConfig {
    unsigned int smoke_00;
    unsigned int cloud_04;
    unsigned int trail_08;
    unsigned int glare_0C;
} ExplosionColorConfig;

typedef struct Particle {
    Vec3 position_00;
    Vec3 velocity_0C;
    float size_18;
    float drag_1C;
    float life_20;
    float fade_time_24;
    float fade_rate_28;
    float turn_cosine_2C;
    float turn_sine_30;
    float spin_sine_34;
    float spin_cosine_38;
    float growth_3C;
    unsigned int color_40;
    float gravity_44;
    float wobble_48;
    int field_4C;
} Particle;

extern int D_L03_00296D74;
extern int D_L03_00296D78;
extern int D_L03_00296D7C;
extern int D_L03_00296D80;
extern unsigned char g_cam_HasBeenUpdated;
extern MATRIX4 g_cam_worldMat;
extern const MATRIX4 g_identityMatrix;
extern const Vec3 G_ZeroVector;

extern int rand(void);
extern float acosf(float x);
extern float cosf(float x);
extern float sqrtf(float x);
extern Particle *PAR_Emit__FPiii(int *granted, int emitter, int wanted);
extern void SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(int kind, const VEC4 *pos, const VEC4 *velocity, float size, float startScale, float endScale,
                                                          unsigned int startColor, unsigned int endColor, float drag, float life, int fade, float spin,
                                                          int flag, int force);

static __inline__ const MATRIX4 *CameraMatrix(void)
{
    if (g_cam_HasBeenUpdated) {
        return &g_cam_worldMat;
    }
    return 0;
}

static __inline__ float Random(void)
{
    return rand() * 4.656612873077393e-10f;
}

static __inline__ float RandomBelow(float limit)
{
    return limit * Random();
}

static __inline__ float RandomRange(float low, float high)
{
    return low + RandomBelow(high - low);
}

static __inline__ float RandomOffset(float width)
{
    return width * Random() - width * 0.5f;
}

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ const float *ClampRef(const float *value, const float *low, const float *high)
{
    if (*value < *low) {
        return low;
    }
    if (*high < *value) {
        return high;
    }
    return value;
}

static __inline__ float Clamp(float value, float low, float high)
{
    return *ClampRef(&value, &low, &high);
}

static __inline__ void Copy(Vec3 *out, const Vec3 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
}

static __inline__ void Copy4(VEC4 *out, const VEC4 *v)
{
    out->x = v->x;
    out->y = v->y;
    out->z = v->z;
    out->w = v->w;
}

static __inline__ void Sub(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale3(Vec3 *out, float k, const Vec3 *v)
{
    out->x = k * v->x;
    out->y = k * v->y;
    out->z = k * v->z;
}

/* Scales the three directional parts and leaves w alone. */
static __inline__ void Scale(VEC4 *out, float k, const VEC4 *v)
{
    Scale3((Vec3 *)out, k, (const Vec3 *)v);
}

static __inline__ void Add(VEC4 *out, const VEC4 *a, const VEC4 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
}

static __inline__ float Dot(const VEC4 *a, const VEC4 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

static __inline__ float Length(const VEC4 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ void SetLength(VEC4 *v, float length)
{
    float square = v->x * v->x + v->y * v->y + v->z * v->z;
    float k;

    if (!(square < 9.536743e-7f)) {
        k = length / Sqrt(square);
        v->x *= k;
        v->y *= k;
        v->z *= k;
    }
}

static __inline__ int RandomIndex(int count)
{
    if (count != 0) {
        return rand() % count;
    }
    return 0;
}

static __inline__ float SineFromCosine(float angle, float cosine)
{
    float sine = Sqrt(1.0f - cosine * cosine);

    if (angle < 0.0f) {
        sine = -sine;
    }
    return sine;
}

static __inline__ void InitParticle(Particle *p, const Vec3 *position, const Vec3 *velocity, float size, float drag, float life, float fade, float growth, float gravity, float wobble, float spin, unsigned int color)
{
    float turn;
    float cosine;
    float sine;

    Copy(&p->position_00, position);
    Copy(&p->velocity_0C, velocity);
    p->size_18 = size;
    p->drag_1C = drag;
    p->life_20 = life;
    p->fade_time_24 = fade;
    p->growth_3C = growth;
    p->color_40 = color;
    p->gravity_44 = gravity;
    p->wobble_48 = wobble;
    p->field_4C = 0;
    p->fade_rate_28 = (float)(color >> 24) / p->fade_time_24;
    turn = RandomRange(-3.1415927f, 3.1415927f);
    cosine = cosf(turn);
    sine = SineFromCosine(turn, cosine);
    p->turn_cosine_2C = cosine;
    p->turn_sine_30 = sine;
    cosine = cosf(spin);
    sine = SineFromCosine(spin, cosine);
    p->spin_sine_34 = sine;
    p->spin_cosine_38 = cosine;
}

void Explosion_Start__FPC7MATRIX4PC15ExplosionConfigPC20ExplosionColorConfig(const MATRIX4 *place, const ExplosionConfig *config, const ExplosionColorConfig *colors)
{
    const MATRIX4 *camera;
    unsigned int count;
    VEC4 delta;
    VEC4 position;
    VEC4 direction;
    VEC4 side;
    VEC4 up;
    VEC4 point;
    float distance;
    int wanted;
    int smoke_count;
    int cloud_count;
    int dust_count;
    int glare_count;
    Particle *smoke;
    Particle *smoke_end;
    Particle *cloud;
    Particle *cloud_end;
    Particle *dust;
    Particle *dust_end;
    unsigned int i;

    if (CameraMatrix()) {
        camera = CameraMatrix();
    } else {
        camera = &g_identityMatrix;
    }
    count = config->count_98;
    Sub(&delta, &place->position, &camera->position);
    distance = Length(&delta);
    /* Outside the view of the camera one pass is enough. */
    if (distance > 0.001f) {
        if (acosf(Clamp(Dot(&camera->forward, &delta) / distance, -1.0f, 1.0f)) > 0.8203048f) {
            count = 1;
        }
    }
    wanted = 0;
    if (config->smoke_on_28) {
        wanted = (count - 1) / config->smoke_interval_24 + 1;
    }
    if (config->flash_on_48) {
        wanted += (count - 1) / config->flash_interval_44 + 1;
    }
    smoke_count = 0;
    smoke = wanted > 0 ? PAR_Emit__FPiii(&smoke_count, D_L03_00296D74, wanted) : 0;
    smoke_end = smoke + smoke_count;
    cloud_count = 0;
    wanted = config->smoke_on_28 ? (count - 1) / config->smoke_interval_24 + 1 : 0;
    cloud = wanted > 0 ? PAR_Emit__FPiii(&cloud_count, D_L03_00296D78, wanted) : 0;
    cloud_end = cloud + cloud_count;
    dust_count = 0;
    wanted = config->dust_on_80 ? (count - 1) / config->dust_interval_7C + 1 : 0;
    dust = wanted > 0 ? PAR_Emit__FPiii(&dust_count, D_L03_00296D7C, wanted) : 0;
    dust_end = dust + dust_count;
    for (i = 0; i < count; i++) {
        float ahead;
        float across;
        float above;
        float speed;

        Copy4(&position, &place->position);
        position.x += RandomOffset(0.7f);
        position.y += RandomOffset(0.7f);
        position.z += RandomOffset(0.7f);
        ahead = RandomRange(0.01f, 1.0f);
        across = RandomRange(0.01f, 2.0f) - 1.0f;
        above = RandomRange(0.01f, 1.0f);
        Scale(&direction, ahead, &place->forward);
        Scale(&side, across, &place->right);
        Scale(&up, above, &place->up);
        direction.x += side.x + up.x;
        direction.y += side.y + up.y;
        direction.z += side.z + up.z;
        speed = RandomRange(config->speed_min_00, config->speed_max_04);
        SetLength(&direction, speed);
        if (config->smoke_on_28 && i % config->smoke_interval_24 == 0) {
            float life = RandomRange(config->smoke_life_min_18, config->smoke_life_max_1C);
            float size = RandomRange(config->smoke_size_min_08, config->smoke_size_max_0C);
            float growth = -(size - RandomRange(0.075f, 0.025f)) / life;
            float spin = 0.0f + RandomBelow(0.2f);

            if (RandomIndex(2) == 0) {
                spin = -spin;
            }
            if (smoke != smoke_end) {
                InitParticle(smoke, (Vec3 *)&position, (Vec3 *)&direction, size, config->smoke_drag_10, life, config->smoke_fade_20, growth, config->smoke_gravity_14, 0.0f, spin, colors->smoke_00);
                smoke++;
            }
            if (cloud != cloud_end) {
                InitParticle(cloud, (Vec3 *)&position, (Vec3 *)&direction, size * 1.3f, config->smoke_drag_10, life, config->smoke_fade_20, growth, config->smoke_gravity_14, 0.0f, spin, colors->cloud_04);
                cloud++;
            }
        }
        if (config->flash_on_48 && i % config->flash_interval_44 == 0 && smoke != smoke_end) {
            float size;
            float growth;
            float spin;
            float delay;
            float radius = config->flash_radius_3C;

            Copy4(&point, &place->position);
            point.x += RandomBelow(radius) - config->flash_radius_3C;
            point.y += RandomBelow(radius) - config->flash_radius_3C;
            point.z += RandomBelow(radius) - config->flash_radius_3C;
            size = RandomRange(config->flash_size_min_2C, config->flash_size_max_30);
            growth = -((size - 0.05f) / 60.0f);
            spin = RandomRange(0.03f, 0.2f);
            delay = config->flash_delay_49 ? (float)(i + 1) : 0.0f;
            InitParticle(smoke, (Vec3 *)&point, &G_ZeroVector, size, config->flash_drag_40, config->flash_life_34, config->flash_fade_38, growth, 1.0f, delay, spin, colors->smoke_00);
            smoke++;
        }
        if (config->trail_on_60 && i % config->trail_interval_5C == 0) {
            Scale(&point, 1.0f / speed, &direction);
            SimpleSpark_Spawn__FUcPC4VEC4T1fffUiUiffUcfUcb(0, &position, &point, config->trail_speed_4C, config->trail_distance_50, config->trail_width_54, colors->trail_08, 0, 0.0f, config->trail_lifetime_58, 0, 1.0f, 3, config->trail_flag_9C);
        }
        if (config->dust_on_80 && i % config->dust_interval_7C == 0 && dust != dust_end) {
            direction.x = direction.z = 0.0f;
            direction.y = RandomRange(config->dust_rise_min_64, config->dust_rise_max_68);
            position.x += RandomOffset(1.5f);
            position.y += RandomOffset(1.5f);
            position.z += RandomOffset(1.5f);
            InitParticle(dust, (Vec3 *)&position, (Vec3 *)&direction, config->dust_size_6C, 0.0f, config->dust_life_70, config->dust_fade_74, config->dust_size_6C * 0.2f, 1.0f, 0.0f, 0.02f, config->dust_color_78);
            dust++;
        }
    }
    if (count >= config->count_98 && config->glare_on_94) {
        Particle *glare = PAR_Emit__FPiii(&glare_count, D_L03_00296D80, 1);

        if (glare != 0) {
            Sub(&position, &camera->position, &place->position);
            Scale(&position, 0.25f, &position);
            Add(&direction, &place->position, &position);
            InitParticle(glare, (Vec3 *)&direction, &G_ZeroVector, config->glare_size_84, 0.0f, config->glare_life_8C, config->glare_fade_90, config->glare_growth_88, 0.0f, 0.0f, 0.1f, colors->glare_0C);
        }
    }
}
