/* GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf
 * -- 512 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Evaluates one queued shake. It turns four rotating pairs by one step, sums
 * their second members in two groups, steps a damped oscillator, and writes a
 * rotation about the third axis and an offset along the first two axes, all
 * scaled by the given weight.
 *
 * Ported from OpenRAC/rac5-sm-decomp
 * src/levels/15_giant_clank_metalis/LEVEL_15_0FD140.c.
 */

typedef struct {
    float x, y, z;
} Vec3;

typedef struct {
    float real;
    float imaginary;
    float cosine;
    float sine;
} Term;

typedef struct {
    char pad00[0x40];
    float kick;
    float sine;
    float cosine;
    float lift;
} Preset;

typedef struct {
    const Preset *preset;
    Term terms[4];
    float x;
    float y;
} Entry;

typedef struct {
    Vec3 right;
    Vec3 up;
    Vec3 front;
    Vec3 position;
} Transform;

extern float sqrtf(float x);

static __inline__ float Sqrt(float x)
{
    return sqrtf(x);
}

static __inline__ void Set(Vec3 *v, float x, float y, float z)
{
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void Rotate(Term *term)
{
    float real = term->real;
    float imaginary = term->imaginary;
    float cosine = term->cosine;
    float sine = term->sine;

    term->real = cosine * real - sine * imaginary;
    term->imaginary = cosine * imaginary + sine * real;
}

static __inline__ float Sum(const Term *term, const Term *end)
{
    float sum = term->imaginary;

    for (term++; term != end; term++) {
        sum += term->imaginary;
    }
    return sum;
}

static __inline__ void Step(Entry *entry, const Preset *preset)
{
    float sine = preset->sine;
    float cosine = preset->cosine;
    float y = (entry->y + entry->x * sine) * cosine;
    float x = y + entry->x * cosine;

    entry->x = x;
    entry->y = y - x * sine;
}

void GCSENEMY_HoverMotorUpdate__FP8MATRIX43P26GCSENEMY_MotorInstanceDataf(Transform *out, Entry *entry, float weight)
{
    const Preset *preset = entry->preset;
    Term *term;
    Term *end;
    float angle;
    float rise;
    float cosine;
    float sine;
    float drop;

    for (term = entry->terms; term != entry->terms + 4; term++) {
        Rotate(term);
    }
    term = entry->terms;
    end = entry->terms + 2;
    angle = term->imaginary;
    for (term++; term != end; term++) {
        angle += term->imaginary;
    }
    angle *= weight;
    rise = Sum(entry->terms + 2, entry->terms + 4);
    cosine = 1.0f / Sqrt(angle * angle + 1.0f);
    sine = angle * cosine;
    drop = cosine - 1.0f;
    Set(&out->up, sine, cosine, 0.0f);
    Set(&out->right, cosine, -out->up.x, 0.0f);
    Set(&out->front, 0.0f, 0.0f, 1.0f);
    entry->y += preset->kick * sine;
    Step(entry, preset);
    Set(&out->position, weight * entry->x, weight * (rise + drop * preset->lift), 0.0f);
}
