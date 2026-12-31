#include <sys/types.h>
#include <libetc.h>
#include <libspu.h>

void _SsInit(void);

void SsInitHot(void)
{
    ResetCallback();
    SpuInitHot();
    _SsInit();
}
