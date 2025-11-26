#include "signal.h"
#include <stdlib.h>


enum TEST_RES get_status(int status)
{
    if (WIFEXITED(status))
        return WEXITSTATUS(status) == 0 ? OK : FAIL;

    return FAIL;
}
