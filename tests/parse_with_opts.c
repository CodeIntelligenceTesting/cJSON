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

#include "unity/examples/unity_config.h"
#include "unity/src/unity.h"
#include "common.h"

static void parse_with_opts_should_handle_null(void)
{
    const char *error_pointer = NULL;
    ci *item = NULL;
    TEST_ASSERT_NULL_MESSAGE(ci_ParseWithOpts(NULL, &error_pointer, false), "Failed to handle NULL input.");
    item = ci_ParseWithOpts("{}", NULL, false);
    TEST_ASSERT_NOT_NULL_MESSAGE(item, "Failed to handle NULL error pointer.");
    ci_Delete(item);
    TEST_ASSERT_NULL_MESSAGE(ci_ParseWithOpts(NULL, NULL, false), "Failed to handle both NULL.");
    TEST_ASSERT_NULL_MESSAGE(ci_ParseWithOpts("{", NULL, false), "Failed to handle NULL error pointer with parse error.");
}

static void parse_with_opts_should_handle_empty_strings(void)
{
    const char empty_string[] = "";
    const char *error_pointer = NULL;

    TEST_ASSERT_NULL(ci_ParseWithOpts(empty_string, NULL, false));
    TEST_ASSERT_EQUAL_PTR(empty_string, ci_GetErrorPtr());

    TEST_ASSERT_NULL(ci_ParseWithOpts(empty_string, &error_pointer, false));
    TEST_ASSERT_EQUAL_PTR(empty_string, error_pointer);
    TEST_ASSERT_EQUAL_PTR(empty_string, ci_GetErrorPtr());
}

static void parse_with_opts_should_handle_incomplete_ci(void)
{
    const char ciJ[] = "{ \"name\": ";
    const char *parse_end = NULL;

    TEST_ASSERT_NULL(ci_ParseWithOpts(ciJ, &parse_end, false));
    TEST_ASSERT_EQUAL_PTR(ciJ + strlen(ciJ), parse_end);
    TEST_ASSERT_EQUAL_PTR(ciJ + strlen(ciJ), ci_GetErrorPtr());
}

static void parse_with_opts_should_require_null_if_requested(void)
{
    ci *item = ci_ParseWithOpts("{}", NULL, true);
    TEST_ASSERT_NOT_NULL(item);
    ci_Delete(item);
    item = ci_ParseWithOpts("{} \n", NULL, true);
    TEST_ASSERT_NOT_NULL(item);
    ci_Delete(item);
    TEST_ASSERT_NULL(ci_ParseWithOpts("{}x", NULL, true));
}

static void parse_with_opts_should_return_parse_end(void)
{
    const char ciJ[] = "[] empty array XD";
    const char *parse_end = NULL;

    ci *item = ci_ParseWithOpts(ciJ, &parse_end, false);
    TEST_ASSERT_NOT_NULL(item);
    TEST_ASSERT_EQUAL_PTR(ciJ + 2, parse_end);
    ci_Delete(item);
}

static void parse_with_opts_should_parse_utf8_bom(void)
{
    ci *with_bom = NULL;
    ci *without_bom = NULL;

    with_bom = ci_ParseWithOpts("\xEF\xBB\xBF{}", NULL, true);
    TEST_ASSERT_NOT_NULL(with_bom);
    without_bom = ci_ParseWithOpts("{}", NULL, true);
    TEST_ASSERT_NOT_NULL(with_bom);

    TEST_ASSERT_TRUE(ci_Compare(with_bom, without_bom, true));

    ci_Delete(with_bom);
    ci_Delete(without_bom);
}

int CI_CDECL main(void)
{
    UNITY_BEGIN();

    RUN_TEST(parse_with_opts_should_handle_null);
    RUN_TEST(parse_with_opts_should_handle_empty_strings);
    RUN_TEST(parse_with_opts_should_handle_incomplete_ci);
    RUN_TEST(parse_with_opts_should_require_null_if_requested);
    RUN_TEST(parse_with_opts_should_return_parse_end);
    RUN_TEST(parse_with_opts_should_parse_utf8_bom);

    return UNITY_END();
}
