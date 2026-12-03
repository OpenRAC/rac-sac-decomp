/* Run the existing handlers in their original order. */

extern int LWMODEL_GetInstanceBuffer__Fv(void);
extern void LWMODEL_PushInstances__Fi(int);

unsigned int LWMODEL_AllocInstances__FUi(int argument1)
{
    unsigned int value1;

    value1 = LWMODEL_GetInstanceBuffer__Fv();
    LWMODEL_PushInstances__Fi(argument1);
    return value1;
}
