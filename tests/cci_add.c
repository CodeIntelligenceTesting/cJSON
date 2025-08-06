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

static void * CI_CDECL failing_malloc(size_t size)
{
    (void)size;
    return NULL;
}

/* work around MSVC error C2322: '...' address of dllimport '...' is not static */
static void CI_CDECL normal_free(void *pointer)
{
    free(pointer);
}

static ci_Hooks failing_hooks = {
    failing_malloc,
    normal_free
};

static void cci_add_null_should_add_null(void)
{
    ci *root = ci_createObject();
    ci *null = NULL;

    ci_addNullToObject(root, "null");

    TEST_ASSERT_NOT_NULL(null = ci_getObjectItemCaseSensitive(root, "null"));
    TEST_ASSERT_EQUAL_INT(null->type, ci_NULL);

    ci_delete(root);
}

static void cci_add_null_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addNullToObject(NULL, "null"));
    TEST_ASSERT_NULL(ci_addNullToObject(root, NULL));

    ci_delete(root);
}

static void cci_add_null_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addNullToObject(root, "null"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_add_true_should_add_true(void)
{
    ci *root = ci_createObject();
    ci *true_item = NULL;

    ci_addTrueToObject(root, "true");

    TEST_ASSERT_NOT_NULL(true_item = ci_getObjectItemCaseSensitive(root, "true"));
    TEST_ASSERT_EQUAL_INT(true_item->type, ci_True);

    ci_delete(root);
}

static void cci_add_true_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addTrueToObject(NULL, "true"));
    TEST_ASSERT_NULL(ci_addTrueToObject(root, NULL));

    ci_delete(root);
}

static void cci_add_true_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addTrueToObject(root, "true"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_create_int_array_should_fail_on_allocation_failure(void)
{
    int numbers[] = {1, 2, 3};

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_createIntArray(numbers, 3));

    ci_initHooks(NULL);
}

static void cci_create_float_array_should_fail_on_allocation_failure(void)
{
    float numbers[] = {1.0f, 2.0f, 3.0f};

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_createFloatArray(numbers, 3));

    ci_initHooks(NULL);
}

static void cci_create_double_array_should_fail_on_allocation_failure(void)
{
    double numbers[] = {1.0, 2.0, 3.0};

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_createDoubleArray(numbers, 3));

    ci_initHooks(NULL);
}

static void cci_create_string_array_should_fail_on_allocation_failure(void)
{
    const char* strings[] = {"1", "2", "3"};

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_createStringArray(strings, 3));

    ci_initHooks(NULL);
}

static void cci_add_false_should_add_false(void)
{
    ci *root = ci_createObject();
    ci *false_item = NULL;

    ci_addFalseToObject(root, "false");

    TEST_ASSERT_NOT_NULL(false_item = ci_getObjectItemCaseSensitive(root, "false"));
    TEST_ASSERT_EQUAL_INT(false_item->type, ci_False);

    ci_delete(root);
}

static void cci_add_false_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addFalseToObject(NULL, "false"));
    TEST_ASSERT_NULL(ci_addFalseToObject(root, NULL));

    ci_delete(root);
}

static void cci_add_false_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addFalseToObject(root, "false"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_add_bool_should_add_bool(void)
{
    ci *root = ci_createObject();
    ci *true_item = NULL;
    ci *false_item = NULL;

    /* true */
    ci_addBoolToObject(root, "true", true);
    TEST_ASSERT_NOT_NULL(true_item = ci_getObjectItemCaseSensitive(root, "true"));
    TEST_ASSERT_EQUAL_INT(true_item->type, ci_True);

    /* false */
    ci_addBoolToObject(root, "false", false);
    TEST_ASSERT_NOT_NULL(false_item = ci_getObjectItemCaseSensitive(root, "false"));
    TEST_ASSERT_EQUAL_INT(false_item->type, ci_False);

    ci_delete(root);
}

static void cci_add_bool_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addBoolToObject(NULL, "false", false));
    TEST_ASSERT_NULL(ci_addBoolToObject(root, NULL, false));

    ci_delete(root);
}

static void cci_add_bool_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addBoolToObject(root, "false", false));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_add_number_should_add_number(void)
{
    ci *root = ci_createObject();
    ci *number = NULL;

    ci_addNumberToObject(root, "number", 42);

    TEST_ASSERT_NOT_NULL(number = ci_getObjectItemCaseSensitive(root, "number"));

    TEST_ASSERT_EQUAL_INT(number->type, ci_Number);
    TEST_ASSERT_EQUAL_DOUBLE(number->valuedouble, 42);
    TEST_ASSERT_EQUAL_INT(number->valueint, 42);

    ci_delete(root);
}

static void cci_add_number_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addNumberToObject(NULL, "number", 42));
    TEST_ASSERT_NULL(ci_addNumberToObject(root, NULL, 42));

    ci_delete(root);
}

static void cci_add_number_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addNumberToObject(root, "number", 42));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_add_string_should_add_string(void)
{
    ci *root = ci_createObject();
    ci *string = NULL;

    ci_addStringToObject(root, "string", "Hello World!");

    TEST_ASSERT_NOT_NULL(string = ci_getObjectItemCaseSensitive(root, "string"));
    TEST_ASSERT_EQUAL_INT(string->type, ci_String);
    TEST_ASSERT_EQUAL_STRING(string->valuestring, "Hello World!");

    ci_delete(root);
}

static void cci_add_string_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addStringToObject(NULL, "string", "string"));
    TEST_ASSERT_NULL(ci_addStringToObject(root, NULL, "string"));

    ci_delete(root);
}

static void cci_add_string_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addStringToObject(root, "string", "string"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void cci_add_raw_should_add_raw(void)
{
    ci *root = ci_createObject();
    ci *raw = NULL;

    ci_addRawToObject(root, "raw", "{}");

    TEST_ASSERT_NOT_NULL(raw = ci_getObjectItemCaseSensitive(root, "raw"));
    TEST_ASSERT_EQUAL_INT(raw->type, ci_Raw);
    TEST_ASSERT_EQUAL_STRING(raw->valuestring, "{}");

    ci_delete(root);
}

static void cci_add_raw_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addRawToObject(NULL, "raw", "{}"));
    TEST_ASSERT_NULL(ci_addRawToObject(root, NULL, "{}"));

    ci_delete(root);
}

static void cci_add_raw_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addRawToObject(root, "raw", "{}"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void ci_add_object_should_add_object(void)
{
    ci *root = ci_createObject();
    ci *object = NULL;

    ci_addObjectToObject(root, "object");
    TEST_ASSERT_NOT_NULL(object = ci_getObjectItemCaseSensitive(root, "object"));
    TEST_ASSERT_EQUAL_INT(object->type, ci_Object);

    ci_delete(root);
}

static void cci_add_object_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addObjectToObject(NULL, "object"));
    TEST_ASSERT_NULL(ci_addObjectToObject(root, NULL));

    ci_delete(root);
}

static void cci_add_object_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addObjectToObject(root, "object"));

    ci_initHooks(NULL);

    ci_delete(root);
}

static void ci_add_array_should_add_array(void)
{
    ci *root = ci_createObject();
    ci *array = NULL;

    ci_addArrayToObject(root, "array");
    TEST_ASSERT_NOT_NULL(array = ci_getObjectItemCaseSensitive(root, "array"));
    TEST_ASSERT_EQUAL_INT(array->type, ci_Array);

    ci_delete(root);
}

static void cci_add_array_should_fail_with_null_pointers(void)
{
    ci *root = ci_createObject();

    TEST_ASSERT_NULL(ci_addArrayToObject(NULL, "array"));
    TEST_ASSERT_NULL(ci_addArrayToObject(root, NULL));

    ci_delete(root);
}

static void cci_add_array_should_fail_on_allocation_failure(void)
{
    ci *root = ci_createObject();

    ci_initHooks(&failing_hooks);

    TEST_ASSERT_NULL(ci_addArrayToObject(root, "array"));

    ci_initHooks(NULL);

    ci_delete(root);
}

int CI_CDECL main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cci_add_null_should_add_null);
    RUN_TEST(cci_add_null_should_fail_with_null_pointers);
    RUN_TEST(cci_add_null_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_true_should_add_true);
    RUN_TEST(cci_add_true_should_fail_with_null_pointers);
    RUN_TEST(cci_add_true_should_fail_on_allocation_failure);

    RUN_TEST(cci_create_int_array_should_fail_on_allocation_failure);
    RUN_TEST(cci_create_float_array_should_fail_on_allocation_failure);
    RUN_TEST(cci_create_double_array_should_fail_on_allocation_failure);
    RUN_TEST(cci_create_string_array_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_false_should_add_false);
    RUN_TEST(cci_add_false_should_fail_with_null_pointers);
    RUN_TEST(cci_add_false_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_bool_should_add_bool);
    RUN_TEST(cci_add_bool_should_fail_with_null_pointers);
    RUN_TEST(cci_add_bool_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_number_should_add_number);
    RUN_TEST(cci_add_number_should_fail_with_null_pointers);
    RUN_TEST(cci_add_number_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_string_should_add_string);
    RUN_TEST(cci_add_string_should_fail_with_null_pointers);
    RUN_TEST(cci_add_string_should_fail_on_allocation_failure);

    RUN_TEST(cci_add_raw_should_add_raw);
    RUN_TEST(cci_add_raw_should_fail_with_null_pointers);
    RUN_TEST(cci_add_raw_should_fail_on_allocation_failure);

    RUN_TEST(ci_add_object_should_add_object);
    RUN_TEST(cci_add_object_should_fail_with_null_pointers);
    RUN_TEST(cci_add_object_should_fail_on_allocation_failure);

    RUN_TEST(ci_add_array_should_add_array);
    RUN_TEST(cci_add_array_should_fail_with_null_pointers);
    RUN_TEST(cci_add_array_should_fail_on_allocation_failure);

    return UNITY_END();
}
