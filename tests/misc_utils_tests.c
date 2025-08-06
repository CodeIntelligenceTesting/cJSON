/*
  Copyright (c) 2009-2017 Dave Gamble and ci contributors

  Permission is hereby granted, free of charge, to any person obtaining a copy
  of this software and associated documentation files (the "Software"), to deal
  in the Software without restriction, including without limitation the rights
  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
  copies of the Software, and to permit persons to whom the Software is
  furnished to do so, subject to the following conditions:

  The above copyright notice and this permission notice shall be included in
  all copies or substantial portions of the Software.

  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
  THE SOFTWARE.
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unity/examples/unity_config.h"
#include "unity/src/unity.h"
#include "common.h"
#include "../ci_Utils.h"

static void cci_utils_functions_shouldnt_crash_with_null_pointers(void)
{
    ci *item = ci_createString("item");
    TEST_ASSERT_NOT_NULL(item);

    TEST_ASSERT_NULL(ciUtils_GetPointer(item, NULL));
    TEST_ASSERT_NULL(ciUtils_GetPointer(NULL, "pointer"));
    TEST_ASSERT_NULL(ciUtils_GetPointerCaseSensitive(NULL, "pointer"));
    TEST_ASSERT_NULL(ciUtils_GetPointerCaseSensitive(item, NULL));
    TEST_ASSERT_NULL(ciUtils_GeneratePatches(item, NULL));
    TEST_ASSERT_NULL(ciUtils_GeneratePatches(NULL, item));
    TEST_ASSERT_NULL(ciUtils_GeneratePatchesCaseSensitive(item, NULL));
    TEST_ASSERT_NULL(ciUtils_GeneratePatchesCaseSensitive(NULL, item));
    ciUtils_AddPatchToArray(item, "path", "add", NULL);
    ciUtils_AddPatchToArray(item, "path", NULL, item);
    ciUtils_AddPatchToArray(item, NULL, "add", item);
    ciUtils_AddPatchToArray(NULL, "path", "add", item);
    ciUtils_ApplyPatches(item, NULL);
    ciUtils_ApplyPatches(NULL, item);
    ciUtils_ApplyPatchesCaseSensitive(item, NULL);
    ciUtils_ApplyPatchesCaseSensitive(NULL, item);
    TEST_ASSERT_NULL(ciUtils_MergePatch(item, NULL));
    item = ci_createString("item");
    TEST_ASSERT_NULL(ciUtils_MergePatchCaseSensitive(item, NULL));
    item = ci_createString("item");
    /* these calls are actually valid */
    /* ciUtils_MergePatch(NULL, item); */
    /* ciUtils_MergePatchCaseSensitive(NULL, item);*/
    /* ciUtils_GenerateMergePatch(item, NULL); */
    /* ciUtils_GenerateMergePatch(NULL, item); */
    /* ciUtils_GenerateMergePatchCaseSensitive(item, NULL); */
    /* ciUtils_GenerateMergePatchCaseSensitive(NULL, item); */

    TEST_ASSERT_NULL(ciUtils_FindPointerFromObjectTo(item, NULL));
    TEST_ASSERT_NULL(ciUtils_FindPointerFromObjectTo(NULL, item));
    ciUtils_SortObject(NULL);
    ciUtils_SortObjectCaseSensitive(NULL);

    ci_delete(item);
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cci_utils_functions_shouldnt_crash_with_null_pointers);

    return UNITY_END();
}
