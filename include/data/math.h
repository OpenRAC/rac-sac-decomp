/* Vectors, ranges and the constants of the mathematics library. */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Vec4;

typedef struct {
    f32 m[4][4];
} Matrix;

typedef struct {
    f32 right;
    f32 forward;
} HorizontalDistances;

typedef struct {
    f32 x;
    f32 y;
} Vec2;

typedef struct {
    Vec3 xyz;
    u8 unk_0C[4];
} VectorSlot;

typedef struct {
    f32 coefficients[11];
    f32 one;
    f32 huge[2];
    f32 scale_up;
    f32 scale_down;
    f32 unk_40;
    f32 unk_44;
} AtanfConstants;

typedef struct {
    u32 low;
    u32 high;
} DoubleWords;

typedef struct {
    Vec3 vectors[5];
    u8 unk_3C[4];
} FiveVectors;

typedef struct {
    f32 min;
    f32 max;
} FloatRange;

typedef struct {
    f32 x;
    f32 z;
} HorizontalOffset;

typedef struct {
    Vec3 center;
    f32 radius;
} LocalSphere;

typedef struct {
    f32 m[3][3];
    u8 unk_24[4];
} Matrix3Block;

typedef struct {
    f32 m[4][3];
} Matrix43;

typedef struct {
    f32 stiffness;
    f32 damping;
} NavSpring;

typedef struct {
    f32 speed_min;
    f32 speed_max;
    f32 amplitude_min;
    f32 amplitude_max;
} OscillatorRange;

typedef struct {
    f32 log_low[2];
    f32 zero;
    f32 one;
    f32 two;
    f32 integer_limit;
    f32 huge;
    f32 tiny;
    f32 log_coefficients[6];
    f32 exponential_coefficients[5];
    f32 log_two;
    f32 log_two_high;
    f32 log_two_low;
    f32 overflow_threshold;
    f32 log_scale;
    f32 log_scale_high;
    f32 log_scale_low;
    f32 inverse_log_two;
    f32 inverse_log_two_high;
    f32 inverse_log_two_low;
} PowfConstants;

typedef struct {
    s32 x;
    s32 y;
} ScreenPoint;

typedef struct {
    Vec3 vectors[7];
    u8 unk_54[4];
} SevenVectors;

typedef struct {
    f32 acceleration;
    f32 deceleration;
    f32 max_speed;
} SpringParams;

typedef struct {
    SpringParams params;
    u8 unk_0C[4];
} SpringParamsSlot;

typedef struct {
    Vec3 vectors[3];
    u8 unk_24[4];
} ThreeVectors;

typedef struct {
    Vec3 xyz;
    u8 unk_0C[12];
} VectorSlotPair;
