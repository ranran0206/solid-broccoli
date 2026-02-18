#include "dog_app.h"

int main(void)
{
    DOG_AppInit();
    while (1)
    {
        DOG_AppTask();
    }
}
