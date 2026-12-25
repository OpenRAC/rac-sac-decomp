/* func_00104908 -- 1540 bytes.
 *
 * Draws one frame of the model of a level transition. Without a model it draws
 * with the unit matrix. Otherwise it moves the model along the current path: it
 * blends the position and the rotation of two neighbouring keys and goes on to
 * the next frame, key and path. After the last key it waits for some frames, at
 * the end of which the view turns by a quarter; when bit 39 of the shared flags
 * is set the wait is 35 frames long and the screen starts to fade out. While it
 * waits, the model stands at a fixed place in front of the camera. The view
 * also turns a little on every frame, to one side or the other.
 */

#define PI 3.14159265f

typedef struct {
    int value;
} Counter;

typedef struct {
    float x, y, z;
} VEC3;

typedef struct {
    float x, y, z, w;
} VEC4;

typedef struct {
    float x, y, z, w;
} QUAT;

typedef struct {
    char pad_00[0x68];
    float step;                     /* 0x68: one over the frames of a key */
    float angle;                    /* 0x6C */
    int turn_back;                  /* 0x70 */
    int leaving;                    /* 0x74 */
    int unk_78;
    int has_model;                  /* 0x7C */
} Transition;

typedef struct {
    char pad_00[0x38];
    unsigned long low : 38;         /* 0x38 */
    unsigned long fade_out : 1;
    unsigned long loaded : 1;
    unsigned long high : 24;
} SharedState;

extern int D_001AED5C;              /* number of paths */
extern int D_001AED60[];            /* number of keys of each path */
extern int D_001AED78;              /* current path */
extern Counter D_001AED7C;          /* current key */
extern int D_001AED80;              /* current frame */
extern int D_001AED84;              /* frames of a key */
extern int D_001AED88;              /* frames to wait after a path */
extern int D_001AED8C;              /* frames left to wait */
extern float *D_001B1A78[];         /* positions of each path */
extern QUAT *D_001B1A90[];          /* rotations of each path */
extern SharedState D_00206320;
extern char D_00297550[];           /* loading screen */

extern void func_00101558(void);
extern void func_00101698(void);
extern void func_001022C0(float *angle);
extern void func_001022D0(float angle);
extern void func_001029D0(void *screen, float (*matrix)[4]);
extern void func_00179720(float (*out)[4], float (*in)[4], VEC4 *offset);
extern void func_00179998(float (*out)[4]);

static __inline__ float Dot(const QUAT *a, const QUAT *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

static __inline__ unsigned char IsLoaded(const SharedState *state)
{
    return state->loaded;
}

static __inline__ void QuatToMatrix(float (*m)[4], const QUAT *q)
{
    float y = q->y;
    float z = q->z;
    float x = q->x;
    float w = q->w;

    m[0][0] = 1.0f - 2.0f * (y * y + z * z);
    m[1][0] = 2.0f * (x * y - w * z);
    m[2][0] = 2.0f * (x * z + w * y);
    m[0][1] = 2.0f * (x * y + w * z);
    m[1][1] = 1.0f - 2.0f * (x * x + z * z);
    m[2][1] = 2.0f * (y * z - w * x);
    m[0][2] = 2.0f * (x * z - w * y);
    m[1][2] = 2.0f * (y * z + w * x);
    m[2][2] = 1.0f - 2.0f * (x * x + y * y);
}

void func_00104908(Transition *self)
{
    float unit[4][4];

    if (!self->has_model) {
        func_00101558();
        func_00179998(unit);
        func_001029D0(D_00297550, unit);
        func_00101698();
    } else {
        VEC4 position;
        QUAT blended;
        QUAT near;
        float matrix[4][4];
        float angle;
        QUAT *rotation;
        float t;
        float s;

        s = ((float)D_001AED84 - (float)D_001AED80) * self->step;
        t = (float)D_001AED80 * self->step;
        func_00101558();
        func_00179998(unit);
        if (D_001AED8C > 0) {
            D_001AED8C--;
            if (D_001AED8C == 0) {
                self->angle += PI / 2.0f;
                if (self->angle > PI)
                    self->angle = -PI / 2.0f;
                func_001022D0(self->angle);
                if (self->turn_back)
                    self->turn_back = 0;
                else
                    self->turn_back = 1;
            }
            position.x = 0.0f;
            position.y = 100.0f;
            position.z = 5.0f;
            rotation = D_001B1A90[0];
            if (self->leaving && D_001AED8C == 2) {
                self->leaving = 0;
                D_00206320.loaded = 0;
            }
        } else {
            if (D_001AED80 % D_001AED84 != 0 && D_001AED7C.value < D_001AED60[D_001AED78] - 2) {
                int key = D_001AED7C.value;
                int next = key + 1;
                int i = key * 3;
                const float *p = D_001B1A78[D_001AED78];
                const QUAT *a;
                const QUAT *b;
                float length;

                position.x = p[i] * s + p[i + 3] * t;
                position.y = p[i + 1] * s + p[i + 4] * t;
                position.z = p[i + 2] * s + p[i + 5] * t;
                a = &D_001B1A90[D_001AED78][key];
                b = &D_001B1A90[D_001AED78][next];
                if (Dot(a, b) < 0.0f) {
                    near.x = -b->x;
                    near.y = -b->y;
                    near.z = -b->z;
                    near.w = -b->w;
                } else {
                    near.x = b->x;
                    near.y = b->y;
                    near.z = b->z;
                    near.w = b->w;
                }
                blended.w = a->w + (near.w - a->w) * t;
                blended.x = a->x + (near.x - a->x) * t;
                blended.y = a->y + (near.y - a->y) * t;
                blended.z = a->z + (near.z - a->z) * t;
                length = 1.0f / (blended.x * blended.x + blended.y * blended.y + blended.z * blended.z
                                 + blended.w * blended.w);
                blended.w /= length;
                blended.x /= length;
                blended.y /= length;
                blended.z /= length;
                rotation = &blended;
            } else {
                const float *p = D_001B1A78[D_001AED78];
                int key = D_001AED7C.value;

                position.x = p[key * 3];
                position.y = p[key * 3 + 1];
                position.z = p[key * 3 + 2];
                rotation = &D_001B1A90[D_001AED78][key];
            }
            D_001AED80++;
            if (D_001AED80 == D_001AED84) {
                D_001AED80 = 0;
                D_001AED7C.value++;
                if (D_001AED7C.value >= D_001AED60[D_001AED78]) {
                    D_001AED7C.value = 0;
                    D_001AED78++;
                    if (D_001AED78 >= D_001AED5C)
                        D_001AED78 = 0;
                    if (IsLoaded(&D_00206320)) {
                        D_001AED8C = 35;
                        self->leaving = 1;
                        D_00206320.fade_out = 1;
                    } else {
                        D_001AED8C = D_001AED88;
                    }
                }
            }
        }
        func_001022C0(&angle);
        if (self->turn_back)
            angle += 0.0002f;
        else
            angle -= 0.0002f;
        func_001022D0(angle);
        position.w = 1.0f;
        func_00179720(matrix, unit, &position);
        QuatToMatrix(matrix, rotation);
        func_001029D0(D_00297550, matrix);
        func_00101698();
    }
}
