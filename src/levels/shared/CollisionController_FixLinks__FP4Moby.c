/* Resolve or initialize the links stored by this object. */

struct Moby {
    unsigned char prefix[0x54];
    unsigned char *linkData;
    unsigned char *runtimeData;
};

extern void * memset(void *, int, unsigned int);

unsigned char * CollisionController_FixLinks__FP4Moby(struct Moby *object)
{
    unsigned char *result;

    result = memset(object->runtimeData,0,0x180);
    return result;
}
