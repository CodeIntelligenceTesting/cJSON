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

/* CI Apply Merge tests: */
static const char *merges[15][3] =
{
    {"{\"a\":\"b\"}", "{\"a\":\"c\"}", "{\"a\":\"c\"}"},
    {"{\"a\":\"b\"}", "{\"b\":\"c\"}", "{\"a\":\"b\",\"b\":\"c\"}"},
    {"{\"a\":\"b\"}", "{\"a\":null}", "{}"},
    {"{\"a\":\"b\",\"b\":\"c\"}", "{\"a\":null}", "{\"b\":\"c\"}"},
    {"{\"a\":[\"b\"]}", "{\"a\":\"c\"}", "{\"a\":\"c\"}"},
    {"{\"a\":\"c\"}", "{\"a\":[\"b\"]}", "{\"a\":[\"b\"]}"},
    {"{\"a\":{\"b\":\"c\"}}", "{\"a\":{\"b\":\"d\",\"c\":null}}", "{\"a\":{\"b\":\"d\"}}"},
    {"{\"a\":[{\"b\":\"c\"}]}", "{\"a\":[1]}", "{\"a\":[1]}"},
    {"[\"a\",\"b\"]", "[\"c\",\"d\"]", "[\"c\",\"d\"]"},
    {"{\"a\":\"b\"}", "[\"c\"]", "[\"c\"]"},
    {"{\"a\":\"foo\"}", "null", "null"},
    {"{\"a\":\"foo\"}", "\"bar\"", "\"bar\""},
    {"{\"e\":null}", "{\"a\":1}", "{\"e\":null,\"a\":1}"},
    {"[1,2]", "{\"a\":\"b\",\"c\":null}", "{\"a\":\"b\"}"},
    {"{}","{\"a\":{\"bb\":{\"ccc\":null}}}", "{\"a\":{\"bb\":{}}}"}
};

static void ci_pointer_tests(void)
{
    ci *root = NULL;
    const char *ci=
        "{"
        "\"foo\": [\"bar\", \"baz\"],"
        "\"\": 0,"
        "\"a/b\": 1,"
        "\"c%d\": 2,"
        "\"e^f\": 3,"
        "\"g|h\": 4,"
        "\"i\\\\j\": 5,"
        "\"k\\\"l\": 6,"
        "\" \": 7,"
        "\"m~n\": 8"
        "}";

    root = ci_parse(ci);

    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, ""), root);
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/foo"), ci_getObjectItem(root, "foo"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/foo/0"), ci_getObjectItem(root, "foo")->child);
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/foo/0"), ci_getObjectItem(root, "foo")->child);
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/"), ci_getObjectItem(root, ""));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/a~1b"), ci_getObjectItem(root, "a/b"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/c%d"), ci_getObjectItem(root, "c%d"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/c^f"), ci_getObjectItem(root, "c^f"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/c|f"), ci_getObjectItem(root, "c|f"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/i\\j"), ci_getObjectItem(root, "i\\j"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/k\"l"), ci_getObjectItem(root, "k\"l"));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/ "), ci_getObjectItem(root, " "));
    TEST_ASSERT_EQUAL_PTR(ciUtils_GetPointer(root, "/m~0n"), ci_getObjectItem(root, "m~n"));

    ci_delete(root);
}

static void misc_tests(void)
{
    /* Misc tests */
    int numbers[10] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
    ci *object = NULL;
    ci *object1 = NULL;
    ci *object2 = NULL;
    ci *object3 = NULL;
    ci *object4 = NULL;
    ci *nums = NULL;
    ci *num6 = NULL;
    char *pointer = NULL;

    printf("CI Pointer construct\n");
    object = ci_createObject();
    nums = ci_createIntArray(numbers, 10);
    num6 = ci_getArrayItem(nums, 6);
    ci_addItemToObject(object, "numbers", nums);

    pointer = ciUtils_FindPointerFromObjectTo(object, num6);
    TEST_ASSERT_EQUAL_STRING("/numbers/6", pointer);
    free(pointer);

    pointer = ciUtils_FindPointerFromObjectTo(object, nums);
    TEST_ASSERT_EQUAL_STRING("/numbers", pointer);
    free(pointer);

    pointer = ciUtils_FindPointerFromObjectTo(object, object);
    TEST_ASSERT_EQUAL_STRING("", pointer);
    free(pointer);

    object1 = ci_createObject();
    object2 = ci_createString("m~n");
    ci_addItemToObject(object1, "m~n", object2);
    pointer = ciUtils_FindPointerFromObjectTo(object1, object2);
    TEST_ASSERT_EQUAL_STRING("/m~0n",pointer);
    free(pointer);

    object3 = ci_createObject();
    object4 = ci_createString("m/n");
    ci_addItemToObject(object3, "m/n", object4);
    pointer = ciUtils_FindPointerFromObjectTo(object3, object4);
    TEST_ASSERT_EQUAL_STRING("/m~1n",pointer);
    free(pointer);

    ci_delete(object);
    ci_delete(object1);
    ci_delete(object3);
}

static void sort_tests(void)
{
    /* Misc tests */
    const char *random = "QWERTYUIOPASDFGHJKLZXCVBNM";
    char buf[2] = {'\0', '\0'};
    ci *sortme = NULL;
    size_t i = 0;
    ci *current_element = NULL;

    /* CI Sort test: */
    sortme = ci_createObject();
    for (i = 0; i < 26; i++)
    {
        buf[0] = random[i];
        ci_addItemToObject(sortme, buf, ci_createNumber(1));
    }

    ciUtils_SortObject(sortme);

    /* check sorting */
    current_element = sortme->child->next;
    for (i = 1; (i < 26) && (current_element != NULL) && (current_element->prev != NULL); i++)
    {
        TEST_ASSERT_TRUE(current_element->string[0] >= current_element->prev->string[0]);
        current_element = current_element->next;
    }

    ci_delete(sortme);
}

static void merge_tests(void)
{
    size_t i = 0;
    char *patchtext = NULL;
    char *after = NULL;

    /* Merge tests: */
    printf("CI Merge Patch tests\n");
    for (i = 0; i < 15; i++)
    {
        ci *object_to_be_merged = ci_parse(merges[i][0]);
        ci *patch = ci_parse(merges[i][1]);
        patchtext = ci_printUnformatted(patch);
        object_to_be_merged = ciUtils_MergePatch(object_to_be_merged, patch);
        after = ci_printUnformatted(object_to_be_merged);
        TEST_ASSERT_EQUAL_STRING(merges[i][2], after);

        free(patchtext);
        free(after);
        ci_delete(object_to_be_merged);
        ci_delete(patch);
    }
}

static void generate_merge_tests(void)
{
    size_t i = 0;
    char *patchedtext = NULL;

    /* Generate Merge tests: */
    for (i = 0; i < 15; i++)
    {
        ci *from = ci_parse(merges[i][0]);
        ci *to = ci_parse(merges[i][2]);
        ci *patch = ciUtils_GenerateMergePatch(from,to);
        from = ciUtils_MergePatch(from,patch);
        patchedtext = ci_printUnformatted(from);
        TEST_ASSERT_EQUAL_STRING(merges[i][2], patchedtext);

        ci_delete(from);
        ci_delete(to);
        ci_delete(patch);
        free(patchedtext);
    }
}

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(ci_pointer_tests);
    RUN_TEST(misc_tests);
    RUN_TEST(sort_tests);
    RUN_TEST(merge_tests);
    RUN_TEST(generate_merge_tests);

    return UNITY_END();
}
