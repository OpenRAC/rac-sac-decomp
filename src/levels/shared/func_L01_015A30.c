/* func_L01_015A30 -- 844 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Fills the working record of a sweep between two points with a radius at each
 * end. It stores the difference vector, its unit vector in both directions
 * with two perpendicular vectors, the length and its reciprocal, the square
 * and maximum of the radii, and the ratios that locate the tip of the cone. It
 * then computes the box that encloses both ends including the extents along
 * the up and side vectors, and sets both nearest-hit distances to 1e30.
 *
 * Ported from OpenRAC/rac5-sm-decomp src/levels/01_pokitaru/LEVEL_01_00C518.c.
 */

typedef struct Vec3 {
    float x, y, z;
} Vec3;

typedef struct Query {
    char pad_00[0xC];
    float end_0C[3];
    float start_18[3];
    float end_radius_24;
    float start_radius_28;
    char pad_2C[0x38 - 0x2C];
    float value_38;
    float value_3C;
    float up_40[3];
    float side_4C[3];
    float top_58;
    float bottom_5C;
    float width_60;
} Query;

typedef struct Work {
    Vec3 left_00;
    Vec3 up_0C;
    Vec3 forward_18;
    Vec3 delta_24;
    Vec3 back_30;
    float start_square_3C;
    float max_radius_40;
    float ratio_44;
    float inverse_ratio_48;
    float length_4C;
    float inverse_length_50;
    float apex_54;
    float slope_58;
    float low_5C[3];
    float high_68[3];
    char pad_74[0x98 - 0x74];
    Vec3 end_98;
    float value_A4;
    float value_A8;
    float value_AC;
    char pad_B0[0xBC - 0xB0];
    float nearest_BC;
    float nearest_C0;
} Work;

extern float sqrtf(float x);
extern void VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(Vec3 *left, Vec3 *up, Vec3 *forward);

static __inline__ void Subtract(Vec3 *out, Vec3 *a, Vec3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
}

static __inline__ void Scale(Vec3 *out, float k, Vec3 *in)
{
    out->x = k * in->x;
    out->y = k * in->y;
    out->z = k * in->z;
}

static __inline__ float Length(Vec3 *v)
{
    return sqrtf(v->x * v->x + v->y * v->y + v->z * v->z);
}

static __inline__ float *Max(float *a, float *b)
{
    return *a > *b ? a : b;
}

static __inline__ float *Min(float *a, float *b)
{
    return *a < *b ? a : b;
}

void func_L01_015A30(Work *work, Query *query)
{
    int i;

    Subtract(&work->delta_24, (Vec3 *)query->end_0C, (Vec3 *)query->start_18);
    work->start_square_3C = query->start_radius_28 * query->start_radius_28;
    work->max_radius_40 = *Max(&query->start_radius_28, &query->end_radius_24);
    work->ratio_44 = -query->start_radius_28 / (query->start_radius_28 - query->end_radius_24);
    work->inverse_ratio_48 = 1.0f / work->ratio_44;
    work->length_4C = Length(&work->delta_24);
    work->inverse_length_50 = 1.0f / work->length_4C;
    Scale(&work->forward_18, work->inverse_length_50, &work->delta_24);
    VEC_LookAtUpLeft__FP4VEC3T0PC4VEC3(&work->left_00, &work->up_0C, &work->forward_18);
    Scale(&work->back_30, -work->inverse_length_50, &work->delta_24);
    work->value_A4 = -1.0f;
    work->apex_54 = work->length_4C * work->ratio_44;
    work->slope_58 = work->inverse_length_50 * work->inverse_ratio_48;
    work->end_98 = *(Vec3 *)query->end_0C;
    work->value_A8 = query->value_38;
    work->value_AC = query->value_3C;
    work->nearest_BC = 1.0e30f;
    work->nearest_C0 = 1.0e30f;
    for (i = 0; i < 3; i++) {
        float low;
        float high;
        float side;

        if (query->up_40[i] < 0.0f) {
            low = query->bottom_5C;
            high = query->top_58;
        } else {
            low = query->top_58;
            high = query->bottom_5C;
        }
        if (query->side_4C[i] < 0.0f)
            side = -query->width_60;
        else
            side = query->width_60;
        {
            float a = query->end_0C[i] - query->end_radius_24 + query->up_40[i] * low - query->side_4C[i] * side;
            float b = query->start_18[i] - query->start_radius_28;

            work->low_5C[i] = *Min(&a, &b);
        }
        {
            float a = query->end_0C[i] + query->end_radius_24 + query->up_40[i] * high + query->side_4C[i] * side;
            float b = query->start_18[i] + query->start_radius_28;

            work->high_68[i] = *Max(&a, &b);
        }
    }
}
