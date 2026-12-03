/* Forward the operation to the existing handler. */

extern unsigned int sceCdLayerSearchFile(void *, void *, unsigned int);

unsigned int sceCdSearchFile(unsigned int *argument1, char *argument2)
{
    return sceCdLayerSearchFile(argument1, argument2, 0);
}
