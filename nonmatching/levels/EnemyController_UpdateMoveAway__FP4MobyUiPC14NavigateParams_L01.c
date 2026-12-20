/* EnemyController_UpdateMoveAway__FP4MobyUiPC14NavigateParams -- 192 bytes. LEVEL1.REL 0x0CF658 (23 placements).
 *
 * Not a match. Profile gnu-ee-20261015:-O2 -G0.
 * First difference: body byte 0x8C; 5 of 48 words differ. The compiled body
 * is 180 bytes.
 * Computation and calls match, but the branch layout at the end differs:
 * retail returns directly from the rotate path to the epilogue and builds
 * the boolean result with a conditional tail in the navigate path, while
 * the compiled code joins both paths before a single shared tail. Mismatch
 * class: branch layout of an if/else with two return values.
 *
 * Fetches a record from the moby's table, takes a weighted dot product of
 * its direction with a vector and compares against 0.8. If below, it
 * rotates about Y and returns 0; otherwise it moves along the floor and
 * returns whether that succeeded.
 *
 * Reopen with two separate return statements (return 0 after the rotate
 * call, and return a comparison of the navigate result with zero in the
 * other branch) instead of a shared result variable.
 */
extern void GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(char *a, char *b, char *c, float *d, char *e);
extern int Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui(char *nav, char *m, char *p, float *v, unsigned int flag);

int EnemyController_UpdateMoveAway__FP4MobyUiPC14NavigateParams(char *self, unsigned int index, char *params)
{
    char *rec;
    char *obj;
    char *x;
    float *v;
    float buf[3];
    float dot;
    int r;

    rec = *(char **)(self + 0x58) + index * 0x20;
    obj = *(char **)rec;
    x = *(char **)(rec + 4);
    v = (float *)(obj + 0x20);
    buf[0] = *(float *)(rec + 8);
    buf[2] = *(float *)(rec + 0xC);
    buf[1] = 0.0f;
    dot = buf[0] * v[0] + v[1] * buf[1] + buf[2] * v[2];
    if (dot < 0.8f) {
        GU_RotateAboutY__FP7MATRIX4PfT1RC4VEC3RC12SpringParams(obj, x + 8, x + 0xC, buf, params + 0xC);
        r = 0;
    } else {
        r = Navigate_MoveAlongFloor__FP8NavigateP7MATRIX4PC14NavigateParamsPC4VEC3Ui(x, obj, params, v, 0);
        if (r != 0) {
            r = 1;
        } else {
            r = 0;
        }
    }
    return r;
}
