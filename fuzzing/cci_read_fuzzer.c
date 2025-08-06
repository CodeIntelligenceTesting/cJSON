#include <stdlib.h>
#include <stdint.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#include "../ci.h"

int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size); /* required by C89 */

int LLVMFuzzerTestOneInput(const uint8_t* data, size_t size)
{
    ci *ciJ;
    size_t offset = 4;
    unsigned char *copied;
    char *printed_ci = NULL;
    int minify, require_termination, formatted, buffered;


    if(size <= offset) return 0;
    if(data[size-1] != '\0') return 0;
    if(data[0] != '1' && data[0] != '0') return 0;
    if(data[1] != '1' && data[1] != '0') return 0;
    if(data[2] != '1' && data[2] != '0') return 0;
    if(data[3] != '1' && data[3] != '0') return 0;

    minify              = data[0] == '1' ? 1 : 0;
    require_termination = data[1] == '1' ? 1 : 0;
    formatted           = data[2] == '1' ? 1 : 0;
    buffered            = data[3] == '1' ? 1 : 0;

    ciJ = ci_parseWithOpts((const char*)data + offset, NULL, require_termination);

    if(ciJ == NULL) return 0;

    if(buffered)
    {
        printed_ci = ci_printBuffered(ciJ, 1, formatted);
    }
    else
    {
        /* unbuffered printing */
        if(formatted)
        {
            printed_ci = ci_print(ciJ);
        }
        else
        {
            printed_ci = ci_printUnformatted(ciJ);
        }
    }

    if(printed_ci != NULL) free(printed_ci);

    if(minify)
    {
        copied = (unsigned char*)malloc(size);
        if(copied == NULL) return 0;

        memcpy(copied, data, size);

        ci_minify((char*)copied + offset);

        free(copied);
    }

    ci_delete(ciJ);

    return 0;
}

#ifdef __cplusplus
}
#endif

