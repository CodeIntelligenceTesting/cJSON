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

static ci *parse_test_file(const char * const filename)
{
    char *file = NULL;
    ci *ci = NULL;

    file = read_file(filename);
    TEST_ASSERT_NOT_NULL_MESSAGE(file, "Failed to read file.");

    ci = ci_Parse(file);
    TEST_ASSERT_NOT_NULL_MESSAGE(ci, "Failed to parse test ci.");
    TEST_ASSERT_TRUE_MESSAGE(ci_IsArray(ci), "Json is not an array.");

    free(file);

    return ci;
}

static ci_bool test_apply_patch(const ci * const test)
{
    ci *doc = NULL;
    ci *patch = NULL;
    ci *expected = NULL;
    ci *error_element = NULL;
    ci *comment = NULL;
    ci *disabled = NULL;

    ci *object = NULL;
    ci_bool successful = false;

    /* extract all the data out of the test */
    comment = ci_GetObjectItemCaseSensitive(test, "comment");
    if (ci_IsString(comment))
    {
        printf("Testing \"%s\"\n", comment->valuestring);
    }
    else
    {
        printf("Testing unknown\n");
    }

    disabled = ci_GetObjectItemCaseSensitive(test, "disabled");
    if (ci_IsTrue(disabled))
    {
        printf("SKIPPED\n");
        return true;
    }

    doc = ci_GetObjectItemCaseSensitive(test, "doc");
    TEST_ASSERT_NOT_NULL_MESSAGE(doc, "No \"doc\" in the test.");
    patch = ci_GetObjectItemCaseSensitive(test, "patch");
    TEST_ASSERT_NOT_NULL_MESSAGE(patch, "No \"patch\"in the test.");
    /* Make a working copy of 'doc' */
    object = ci_Duplicate(doc, true);
    TEST_ASSERT_NOT_NULL(object);

    expected = ci_GetObjectItemCaseSensitive(test, "expected");
    error_element = ci_GetObjectItemCaseSensitive(test, "error");
    if (error_element != NULL)
    {
        /* excepting an error */
        TEST_ASSERT_TRUE_MESSAGE(0 != ciUtils_ApplyPatchesCaseSensitive(object, patch), "Test didn't fail as it's supposed to.");

        successful = true;
    }
    else
    {
        /* apply the patch */
        TEST_ASSERT_EQUAL_INT_MESSAGE(0, ciUtils_ApplyPatchesCaseSensitive(object, patch), "Failed to apply patches.");
        successful = true;

        if (expected != NULL)
        {
            successful = ci_Compare(object, expected, true);
        }
    }

    ci_Delete(object);

    if (successful)
    {
        printf("OK\n");
    }
    else
    {
        printf("FAILED\n");
    }

    return successful;
}

static ci_bool test_generate_test(ci *test)
{
    ci *doc = NULL;
    ci *patch = NULL;
    ci *expected = NULL;
    ci *disabled = NULL;

    ci *object = NULL;
    ci_bool successful = false;

    char *printed_patch = NULL;

    disabled = ci_GetObjectItemCaseSensitive(test, "disabled");
    if (ci_IsTrue(disabled))
    {
        printf("SKIPPED\n");
        return true;
    }

    doc = ci_GetObjectItemCaseSensitive(test, "doc");
    TEST_ASSERT_NOT_NULL_MESSAGE(doc, "No \"doc\" in the test.");

    /* Make a working copy of 'doc' */
    object = ci_Duplicate(doc, true);
    TEST_ASSERT_NOT_NULL(object);

    expected = ci_GetObjectItemCaseSensitive(test, "expected");
    if (expected == NULL)
    {
        ci_Delete(object);
        /* if there is no expected output, this test doesn't make sense */
        return true;
    }

    patch = ciUtils_GeneratePatchesCaseSensitive(doc, expected);
    TEST_ASSERT_NOT_NULL_MESSAGE(patch, "Failed to generate patches.");

    printed_patch = ci_Print(patch);
    printf("%s\n", printed_patch);
    free(printed_patch);

    /* apply the generated patch */
    TEST_ASSERT_EQUAL_INT_MESSAGE(0, ciUtils_ApplyPatchesCaseSensitive(object, patch), "Failed to apply generated patch.");

    successful = ci_Compare(object, expected, true);

    ci_Delete(patch);
    ci_Delete(object);

    if (successful)
    {
        printf("generated patch: OK\n");
    }
    else
    {
        printf("generated patch: FAILED\n");
    }

    return successful;
}

static void cci_utils_should_pass_ci_patch_test_tests(void)
{
    ci *tests = parse_test_file("ci-patch-tests/tests.ci");
    ci *test = NULL;

    ci_bool failed = false;
    ci_ArrayForEach(test, tests)
    {
        failed |= !test_apply_patch(test);
        failed |= !test_generate_test(test);
    }

    ci_Delete(tests);

    TEST_ASSERT_FALSE_MESSAGE(failed, "Some tests failed.");
}

static void cci_utils_should_pass_ci_patch_test_spec_tests(void)
{
    ci *tests = parse_test_file("ci-patch-tests/spec_tests.ci");
    ci *test = NULL;

    ci_bool failed = false;
    ci_ArrayForEach(test, tests)
    {
        failed |= !test_apply_patch(test);
        failed |= !test_generate_test(test);
    }

    ci_Delete(tests);

    TEST_ASSERT_FALSE_MESSAGE(failed, "Some tests failed.");
}

static void cci_utils_should_pass_ci_patch_test_cci_utils_tests(void)
{
    ci *tests = parse_test_file("ci-patch-tests/cci-utils-tests.ci");
    ci *test = NULL;

    ci_bool failed = false;
    ci_ArrayForEach(test, tests)
    {
        failed |= !test_apply_patch(test);
        failed |= !test_generate_test(test);
    }

    ci_Delete(tests);

    TEST_ASSERT_FALSE_MESSAGE(failed, "Some tests failed.");
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cci_utils_should_pass_ci_patch_test_tests);
    RUN_TEST(cci_utils_should_pass_ci_patch_test_spec_tests);
    RUN_TEST(cci_utils_should_pass_ci_patch_test_cci_utils_tests);

    return UNITY_END();
}
