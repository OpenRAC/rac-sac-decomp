/* OperaSandbag_Init__FP4Moby -- 400 bytes.
 *
 * One source for every placement of this function in the level modules;
 * the placements are listed in config/levels/bodies.tsv.
 *
 * Gives a sandbag moby a random unit direction in its extra data, a random
 * speed within a configured range, and a fixed height value.
 */

typedef struct OperaSandbagData {
    float dirX;             /* 0x00 */
    float dirY;             /* 0x04 */
    float dirZ;             /* 0x08 */
    float speed;            /* 0x0C */
} OperaSandbagData;

typedef struct Moby {
    unsigned char pad_00[0x58];
    OperaSandbagData *data; /* 0x58 */
    unsigned char pad_5C[0x14];
    float value70;          /* 0x70 */
} Moby;

extern float D_L18_0024D0A8[2];
extern int rand(void);
extern float cosf(float x);
extern float sqrtf(float x);

int OperaSandbag_Init__FP4Moby(Moby *self)
{
    OperaSandbagData *data;
    float angle;
    float c;
    float s;
    float r;
    float lo;
    float span;

    data = self->data;
    data->dirZ = (float)rand() * 9.313226e-10f - 1.0f;
    angle = (float)rand() * 2.9258362e-09f - 3.1415927f;
    c = cosf(angle);
    s = sqrtf(1.0f - c * c);
    if (angle < 0.0f) {
        s = -s;
    }
    r = sqrtf(1.0f - data->dirZ * data->dirZ);
    data->dirX = c * r;
    data->dirY = s * r;
    lo = D_L18_0024D0A8[0];
    span = D_L18_0024D0A8[1] - lo;
    data->speed = lo + span * ((float)rand() * 4.656613e-10f);
    self->value70 = 1e+01f;
    return 1;
}
