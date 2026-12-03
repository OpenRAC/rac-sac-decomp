typedef struct { float x, y, z; } Row;
typedef struct { Row r[4]; } Mat;

void func_00106B90(Mat *m)
{
    Row *r1 = &m->r[1];
    Row *r2 = &m->r[2];
    Row *r3 = &m->r[3];

    m->r[0].x = 1.0f; m->r[0].y = 0.0f; m->r[0].z = 0.0f;
    r1->x = 0.0f; r1->y = 1.0f; r1->z = 0.0f;
    r2->x = 0.0f; r2->y = 0.0f; r2->z = 1.0f;
    r3->x = 0.0f; r3->y = 0.0f; r3->z = 0.0f;
}
