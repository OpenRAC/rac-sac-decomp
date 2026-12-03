/* Forward the operation to the existing handler. */

extern int DISPLAY_IsSphereVisible__FPC4VEC3f(void *, float);

int DISPLAY_IsSphereVisible__FPC6Sphere(unsigned char *argument1)
{
    return DISPLAY_IsSphereVisible__FPC4VEC3f(argument1, *(float *)(argument1 + 0xc));
}
