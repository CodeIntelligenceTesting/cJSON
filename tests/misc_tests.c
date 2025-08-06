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

static void cci_Array_foreach_should_loop_over_arrays(void)
{
    ci array[1];
    ci elements[10];
    ci *element_pointer = NULL;
    size_t i = 0;

    memset(array, 0, sizeof(array));
    memset(elements, 0, sizeof(elements));

    /* create array */
    array[0].child = &elements[0];
    elements[0].prev = NULL;
    elements[9].next = NULL;
    for (i = 0; i < 9; i++)
    {
        elements[i].next = &elements[i + 1];
        elements[i + 1].prev = &elements[i];
    }

    i = 0;
    ci_ArrayForEach(element_pointer, array)
    {
        TEST_ASSERT_TRUE_MESSAGE(element_pointer == &elements[i], "Not iterating over array properly");
        i++;
    }
}

static void cci_Array_foreach_should_not_dereference_null_pointer(void)
{
    ci *array = NULL;
    ci *element = NULL;
    ci_ArrayForEach(element, array);
}

static void cci_get_object_item_should_get_object_items(void)
{
    ci *item = NULL;
    ci *found = NULL;

    item = ci_parse("{\"one\":1, \"Two\":2, \"tHree\":3}");

    found = ci_getObjectItem(NULL, "test");
    TEST_ASSERT_NULL_MESSAGE(found, "Failed to fail on NULL pointer.");

    found = ci_getObjectItem(item, NULL);
    TEST_ASSERT_NULL_MESSAGE(found, "Failed to fail on NULL string.");

    found = ci_getObjectItem(item, "one");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find first item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 1);

    found = ci_getObjectItem(item, "tWo");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find first item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 2);

    found = ci_getObjectItem(item, "three");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 3);

    found = ci_getObjectItem(item, "four");
    TEST_ASSERT_NULL_MESSAGE(found, "Should not find something that isn't there.");

    ci_delete(item);
}

static void cci_get_object_item_case_sensitive_should_get_object_items(void)
{
    ci *item = NULL;
    ci *found = NULL;

    item = ci_parse("{\"one\":1, \"Two\":2, \"tHree\":3}");

    found = ci_getObjectItemCaseSensitive(NULL, "test");
    TEST_ASSERT_NULL_MESSAGE(found, "Failed to fail on NULL pointer.");

    found = ci_getObjectItemCaseSensitive(item, NULL);
    TEST_ASSERT_NULL_MESSAGE(found, "Failed to fail on NULL string.");

    found = ci_getObjectItemCaseSensitive(item, "one");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find first item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 1);

    found = ci_getObjectItemCaseSensitive(item, "Two");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find first item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 2);

    found = ci_getObjectItemCaseSensitive(item, "tHree");
    TEST_ASSERT_NOT_NULL_MESSAGE(found, "Failed to find item.");
    TEST_ASSERT_EQUAL_DOUBLE(found->valuedouble, 3);

    found = ci_getObjectItemCaseSensitive(item, "One");
    TEST_ASSERT_NULL_MESSAGE(found, "Should not find something that isn't there.");

    ci_delete(item);
}

static void cci_get_object_item_should_not_crash_with_array(void)
{
    ci *array = NULL;
    ci *found = NULL;
    array = ci_parse("[1]");

    found = ci_getObjectItem(array, "name");
    TEST_ASSERT_NULL(found);

    ci_delete(array);
}

static void cci_get_object_item_case_sensitive_should_not_crash_with_array(void)
{
    ci *array = NULL;
    ci *found = NULL;
    array = ci_parse("[1]");

    found = ci_getObjectItemCaseSensitive(array, "name");
    TEST_ASSERT_NULL(found);

    ci_delete(array);
}

static void typecheck_functions_should_check_type(void)
{
    ci invalid[1];
    ci item[1];
    invalid->type = ci_Invalid;
    invalid->type |= ci_StringIsConst;
    item->type = ci_False;
    item->type |= ci_StringIsConst;

    TEST_ASSERT_FALSE(ci_isInvalid(NULL));
    TEST_ASSERT_FALSE(ci_isInvalid(item));
    TEST_ASSERT_TRUE(ci_isInvalid(invalid));

    item->type = ci_False | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isFalse(NULL));
    TEST_ASSERT_FALSE(ci_isFalse(invalid));
    TEST_ASSERT_TRUE(ci_isFalse(item));
    TEST_ASSERT_TRUE(ci_isBool(item));

    item->type = ci_True | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isTrue(NULL));
    TEST_ASSERT_FALSE(ci_isTrue(invalid));
    TEST_ASSERT_TRUE(ci_isTrue(item));
    TEST_ASSERT_TRUE(ci_isBool(item));

    item->type = ci_NULL | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isNull(NULL));
    TEST_ASSERT_FALSE(ci_isNull(invalid));
    TEST_ASSERT_TRUE(ci_isNull(item));

    item->type = ci_Number | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isNumber(NULL));
    TEST_ASSERT_FALSE(ci_isNumber(invalid));
    TEST_ASSERT_TRUE(ci_isNumber(item));

    item->type = ci_String | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isString(NULL));
    TEST_ASSERT_FALSE(ci_isString(invalid));
    TEST_ASSERT_TRUE(ci_isString(item));

    item->type = ci_Array | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isArray(NULL));
    TEST_ASSERT_FALSE(ci_isArray(invalid));
    TEST_ASSERT_TRUE(ci_isArray(item));

    item->type = ci_Object | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isObject(NULL));
    TEST_ASSERT_FALSE(ci_isObject(invalid));
    TEST_ASSERT_TRUE(ci_isObject(item));

    item->type = ci_Raw | ci_StringIsConst;
    TEST_ASSERT_FALSE(ci_isRaw(NULL));
    TEST_ASSERT_FALSE(ci_isRaw(invalid));
    TEST_ASSERT_TRUE(ci_isRaw(item));
}

static void cci_should_not_parse_to_deeply_nested_cis(void)
{
    char deep_ci[CI_NESTING_LIMIT + 1];
    size_t position = 0;

    for (position = 0; position < sizeof(deep_ci); position++)
    {
        deep_ci[position] = '[';
    }
    deep_ci[sizeof(deep_ci) - 1] = '\0';

    TEST_ASSERT_NULL_MESSAGE(ci_parse(deep_ci), "To deep CIs should not be parsed.");
}

static void cci_should_not_follow_too_deep_circular_references(void)
{
    ci *o = ci_createArray();
    ci *a = ci_createArray();
    ci *b = ci_createArray();
    ci *x;

    ci_addItemToArray(o, a);
    ci_addItemToArray(a, b);
    ci_addItemToArray(b, o);

    x = ci_duplicate(o, 1);
    TEST_ASSERT_NULL(x);
    ci_detachItemFromArray(b, 0);
    ci_delete(o);
}

static void cci_set_number_value_should_set_numbers(void)
{
    ci number[1] = {{NULL, NULL, NULL, ci_Number, NULL, 0, 0, NULL}};

    ci_setNumberValue(number, 1.5);
    TEST_ASSERT_EQUAL(1, number->valueint);
    TEST_ASSERT_EQUAL_DOUBLE(1.5, number->valuedouble);

    ci_setNumberValue(number, -1.5);
    TEST_ASSERT_EQUAL(-1, number->valueint);
    TEST_ASSERT_EQUAL_DOUBLE(-1.5, number->valuedouble);

    ci_setNumberValue(number, 1 + (double)INT_MAX);
    TEST_ASSERT_EQUAL(INT_MAX, number->valueint);
    TEST_ASSERT_EQUAL_DOUBLE(1 + (double)INT_MAX, number->valuedouble);

    ci_setNumberValue(number, -1 + (double)INT_MIN);
    TEST_ASSERT_EQUAL(INT_MIN, number->valueint);
    TEST_ASSERT_EQUAL_DOUBLE(-1 + (double)INT_MIN, number->valuedouble);
}

static void cci_detach_item_via_pointer_should_detach_items(void)
{
    ci list[4];
    ci parent[1];

    memset(list, '\0', sizeof(list));

    /* link the list */
    list[0].next = &(list[1]);
    list[1].next = &(list[2]);
    list[2].next = &(list[3]);

    list[3].prev = &(list[2]);
    list[2].prev = &(list[1]);
    list[1].prev = &(list[0]);
    list[0].prev = &(list[3]);

    parent->child = &list[0];

    /* detach in the middle (list[1]) */
    TEST_ASSERT_TRUE_MESSAGE(ci_detachItemViaPointer(parent, &(list[1])) == &(list[1]), "Failed to detach in the middle.");
    TEST_ASSERT_TRUE_MESSAGE((list[1].prev == NULL) && (list[1].next == NULL), "Didn't set pointers of detached item to NULL.");
    TEST_ASSERT_TRUE((list[0].next == &(list[2])) && (list[2].prev == &(list[0])));

    /* detach beginning (list[0]) */
    TEST_ASSERT_TRUE_MESSAGE(ci_detachItemViaPointer(parent, &(list[0])) == &(list[0]), "Failed to detach beginning.");
    TEST_ASSERT_TRUE_MESSAGE((list[0].prev == NULL) && (list[0].next == NULL), "Didn't set pointers of detached item to NULL.");
    TEST_ASSERT_TRUE_MESSAGE((list[2].prev == &(list[3])) && (parent->child == &(list[2])), "Didn't set the new beginning.");

    /* detach end (list[3])*/
    TEST_ASSERT_TRUE_MESSAGE(ci_detachItemViaPointer(parent, &(list[3])) == &(list[3]), "Failed to detach end.");
    TEST_ASSERT_TRUE_MESSAGE((list[3].prev == NULL) && (list[3].next == NULL), "Didn't set pointers of detached item to NULL.");
    TEST_ASSERT_TRUE_MESSAGE((list[2].next == NULL) && (parent->child == &(list[2])), "Didn't set the new end");

    /* detach single item (list[2]) */
    TEST_ASSERT_TRUE_MESSAGE(ci_detachItemViaPointer(parent, &list[2]) == &list[2], "Failed to detach single item.");
    TEST_ASSERT_TRUE_MESSAGE((list[2].prev == NULL) && (list[2].next == NULL), "Didn't set pointers of detached item to NULL.");
    TEST_ASSERT_NULL_MESSAGE(parent->child, "Child of the parent wasn't set to NULL.");
}

static void cci_detach_item_via_pointer_should_return_null_if_item_prev_is_null(void)
{
    ci list[2];
    ci parent[1];

    memset(list, '\0', sizeof(list));

    /* link the list */
    list[0].next = &(list[1]);

    parent->child = &list[0];
    TEST_ASSERT_NULL_MESSAGE(ci_detachItemViaPointer(parent, &(list[1])), "Failed to detach in the middle.");
    TEST_ASSERT_TRUE_MESSAGE(ci_detachItemViaPointer(parent, &(list[0])) == &(list[0]), "Failed to detach in the middle.");
}

static void cci_replace_item_via_pointer_should_replace_items(void)
{
    ci replacements[3];
    ci *beginning = NULL;
    ci *middle = NULL;
    ci *end = NULL;
    ci *array = NULL;

    beginning = ci_createNull();
    TEST_ASSERT_NOT_NULL(beginning);
    middle = ci_createNull();
    TEST_ASSERT_NOT_NULL(middle);
    end = ci_createNull();
    TEST_ASSERT_NOT_NULL(end);

    array = ci_createArray();
    TEST_ASSERT_NOT_NULL(array);

    ci_addItemToArray(array, beginning);
    ci_addItemToArray(array, middle);
    ci_addItemToArray(array, end);

    memset(replacements, '\0', sizeof(replacements));

    /* replace beginning */
    TEST_ASSERT_TRUE(ci_replaceItemViaPointer(array, beginning, &(replacements[0])));
    TEST_ASSERT_TRUE(replacements[0].prev == end);
    TEST_ASSERT_TRUE(replacements[0].next == middle);
    TEST_ASSERT_TRUE(middle->prev == &(replacements[0]));
    TEST_ASSERT_TRUE(array->child == &(replacements[0]));

    /* replace middle */
    TEST_ASSERT_TRUE(ci_replaceItemViaPointer(array, middle, &(replacements[1])));
    TEST_ASSERT_TRUE(replacements[1].prev == &(replacements[0]));
    TEST_ASSERT_TRUE(replacements[1].next == end);
    TEST_ASSERT_TRUE(end->prev == &(replacements[1]));

    /* replace end */
    TEST_ASSERT_TRUE(ci_replaceItemViaPointer(array, end, &(replacements[2])));
    TEST_ASSERT_TRUE(replacements[2].prev == &(replacements[1]));
    TEST_ASSERT_NULL(replacements[2].next);
    TEST_ASSERT_TRUE(replacements[1].next == &(replacements[2]));

    ci_free(array);
}

static void cci_replace_item_in_object_should_preserve_name(void)
{
    ci root[1] = {{NULL, NULL, NULL, 0, NULL, 0, 0, NULL}};
    ci *child = NULL;
    ci *replacement = NULL;
    ci_bool flag = false;

    child = ci_createNumber(1);
    TEST_ASSERT_NOT_NULL(child);
    replacement = ci_createNumber(2);
    TEST_ASSERT_NOT_NULL(replacement);

    flag = ci_addItemToObject(root, "child", child);
    TEST_ASSERT_TRUE_MESSAGE(flag, "add item to object failed");
    ci_replaceItemInObject(root, "child", replacement);

    TEST_ASSERT_TRUE(root->child == replacement);
    TEST_ASSERT_EQUAL_STRING("child", replacement->string);

    ci_delete(replacement);
}

static void cci_functions_should_not_crash_with_null_pointers(void)
{
    char buffer[10];
    ci *item = ci_createString("item");
    ci *array = ci_createArray();
    ci *item1 = ci_createString("item1");
    ci *item2 = ci_createString("corrupted array item3");
    ci *corruptedString = ci_createString("corrupted");
    struct ci *originalPrev;

    add_item_to_array(array, item1);
    add_item_to_array(array, item2);

    originalPrev = item2->prev;
    item2->prev = NULL;
    free(corruptedString->valuestring);
    corruptedString->valuestring = NULL;

    ci_initHooks(NULL);
    TEST_ASSERT_NULL(ci_parse(NULL));
    TEST_ASSERT_NULL(ci_parseWithOpts(NULL, NULL, true));
    TEST_ASSERT_NULL(ci_print(NULL));
    TEST_ASSERT_NULL(ci_printUnformatted(NULL));
    TEST_ASSERT_NULL(ci_printBuffered(NULL, 10, true));
    TEST_ASSERT_FALSE(ci_printPreallocated(NULL, buffer, sizeof(buffer), true));
    TEST_ASSERT_FALSE(ci_printPreallocated(item, NULL, 1, true));
    ci_delete(NULL);
    ci_getArraySize(NULL);
    TEST_ASSERT_NULL(ci_getArrayItem(NULL, 0));
    TEST_ASSERT_NULL(ci_getObjectItem(NULL, "item"));
    TEST_ASSERT_NULL(ci_getObjectItem(item, NULL));
    TEST_ASSERT_NULL(ci_getObjectItemCaseSensitive(NULL, "item"));
    TEST_ASSERT_NULL(ci_getObjectItemCaseSensitive(item, NULL));
    TEST_ASSERT_FALSE(ci_HasObjectItem(NULL, "item"));
    TEST_ASSERT_FALSE(ci_HasObjectItem(item, NULL));
    TEST_ASSERT_FALSE(ci_isInvalid(NULL));
    TEST_ASSERT_FALSE(ci_isFalse(NULL));
    TEST_ASSERT_FALSE(ci_isTrue(NULL));
    TEST_ASSERT_FALSE(ci_isBool(NULL));
    TEST_ASSERT_FALSE(ci_isNull(NULL));
    TEST_ASSERT_FALSE(ci_isNumber(NULL));
    TEST_ASSERT_FALSE(ci_isString(NULL));
    TEST_ASSERT_FALSE(ci_isArray(NULL));
    TEST_ASSERT_FALSE(ci_isObject(NULL));
    TEST_ASSERT_FALSE(ci_isRaw(NULL));
    TEST_ASSERT_NULL(ci_createString(NULL));
    TEST_ASSERT_NULL(ci_createRaw(NULL));
    TEST_ASSERT_NULL(ci_createIntArray(NULL, 10));
    TEST_ASSERT_NULL(ci_createFloatArray(NULL, 10));
    TEST_ASSERT_NULL(ci_createDoubleArray(NULL, 10));
    TEST_ASSERT_NULL(ci_createStringArray(NULL, 10));
    ci_addItemToArray(NULL, item);
    ci_addItemToArray(item, NULL);
    ci_addItemToObject(item, "item", NULL);
    ci_addItemToObject(item, NULL, item);
    ci_addItemToObject(NULL, "item", item);
    ci_addItemToObjectCS(item, "item", NULL);
    ci_addItemToObjectCS(item, NULL, item);
    ci_addItemToObjectCS(NULL, "item", item);
    ci_addItemReferenceToArray(NULL, item);
    ci_addItemReferenceToArray(item, NULL);
    ci_addItemReferenceToObject(item, "item", NULL);
    ci_addItemReferenceToObject(item, NULL, item);
    ci_addItemReferenceToObject(NULL, "item", item);
    TEST_ASSERT_NULL(ci_detachItemViaPointer(NULL, item));
    TEST_ASSERT_NULL(ci_detachItemViaPointer(item, NULL));
    TEST_ASSERT_NULL(ci_detachItemFromArray(NULL, 0));
    ci_deleteItemFromArray(NULL, 0);
    TEST_ASSERT_NULL(ci_detachItemFromObject(NULL, "item"));
    TEST_ASSERT_NULL(ci_detachItemFromObject(item, NULL));
    TEST_ASSERT_NULL(ci_detachItemFromObjectCaseSensitive(NULL, "item"));
    TEST_ASSERT_NULL(ci_detachItemFromObjectCaseSensitive(item, NULL));
    ci_deleteItemFromObject(NULL, "item");
    ci_deleteItemFromObject(item, NULL);
    ci_deleteItemFromObjectCaseSensitive(NULL, "item");
    ci_deleteItemFromObjectCaseSensitive(item, NULL);
    TEST_ASSERT_FALSE(ci_insertItemInArray(array, 0, NULL));
    TEST_ASSERT_FALSE(ci_insertItemInArray(array, 1, item));
    TEST_ASSERT_FALSE(ci_insertItemInArray(NULL, 0, item));
    TEST_ASSERT_FALSE(ci_insertItemInArray(item, 0, NULL));
    TEST_ASSERT_FALSE(ci_replaceItemViaPointer(NULL, item, item));
    TEST_ASSERT_FALSE(ci_replaceItemViaPointer(item, NULL, item));
    TEST_ASSERT_FALSE(ci_replaceItemViaPointer(item, item, NULL));
    TEST_ASSERT_FALSE(ci_replaceItemInArray(item, 0, NULL));
    TEST_ASSERT_FALSE(ci_replaceItemInArray(NULL, 0, item));
    TEST_ASSERT_FALSE(ci_replaceItemInObject(NULL, "item", item));
    TEST_ASSERT_FALSE(ci_replaceItemInObject(item, NULL, item));
    TEST_ASSERT_FALSE(ci_replaceItemInObject(item, "item", NULL));
    TEST_ASSERT_FALSE(ci_replaceItemInObjectCaseSensitive(NULL, "item", item));
    TEST_ASSERT_FALSE(ci_replaceItemInObjectCaseSensitive(item, NULL, item));
    TEST_ASSERT_FALSE(ci_replaceItemInObjectCaseSensitive(item, "item", NULL));
    TEST_ASSERT_NULL(ci_duplicate(NULL, true));
    TEST_ASSERT_FALSE(ci_compare(item, NULL, false));
    TEST_ASSERT_FALSE(ci_compare(NULL, item, false));
    TEST_ASSERT_NULL(ci_setValuestring(NULL, "test"));
    TEST_ASSERT_NULL(ci_setValuestring(corruptedString, "test"));
    TEST_ASSERT_NULL(ci_setValuestring(item, NULL));
    ci_minify(NULL);
    /* skipped because it is only used via a macro that checks for NULL */
    /* ci_setNumberHelper(NULL, 0); */

    /* restore corrupted item2 to delete it */
    item2->prev = originalPrev;
    ci_delete(corruptedString);
    ci_delete(array);
    ci_delete(item);
}

static void cci_set_valuestring_should_return_null_if_strings_overlap(void)
{       
    ci *obj;
    char* str;
    char* str2;

    obj =  ci_parse("\"foo0z\"");
    
    str =  ci_setValuestring(obj, "abcde");
    str += 1;
    /* The string passed to strcpy overlap which is not allowed.*/
    str2 = ci_setValuestring(obj, str);
    /* If it overlaps, the string will be messed up.*/
    TEST_ASSERT_TRUE(strcmp(str, "bcde") == 0);
    TEST_ASSERT_NULL(str2);
    ci_delete(obj);
}

static void *CI_CDECL failing_realloc(void *pointer, size_t size)
{
    (void)size;
    (void)pointer;
    return NULL;
}

static void ensure_should_fail_on_failed_realloc(void)
{
    printbuffer buffer = {NULL, 10, 0, 0, false, false, {&malloc, &free, &failing_realloc}};
    buffer.buffer = (unsigned char *)malloc(100);
    TEST_ASSERT_NOT_NULL(buffer.buffer);

    TEST_ASSERT_NULL_MESSAGE(ensure(&buffer, 200), "Ensure didn't fail with failing realloc.");
}

static void skip_utf8_bom_should_skip_bom(void)
{
    const unsigned char string[] = "\xEF\xBB\xBF{}";
    parse_buffer buffer = {0, 0, 0, 0, {0, 0, 0}};
    buffer.content = string;
    buffer.length = sizeof(string);
    buffer.hooks = global_hooks;

    TEST_ASSERT_TRUE(skip_utf8_bom(&buffer) == &buffer);
    TEST_ASSERT_EQUAL_UINT(3U, (unsigned int)buffer.offset);
}

static void skip_utf8_bom_should_not_skip_bom_if_not_at_beginning(void)
{
    const unsigned char string[] = " \xEF\xBB\xBF{}";
    parse_buffer buffer = {0, 0, 0, 0, {0, 0, 0}};
    buffer.content = string;
    buffer.length = sizeof(string);
    buffer.hooks = global_hooks;
    buffer.offset = 1;

    TEST_ASSERT_NULL(skip_utf8_bom(&buffer));
}

static void cci_get_string_value_should_get_a_string(void)
{
    ci *string = ci_createString("test");
    ci *number = ci_createNumber(1);

    TEST_ASSERT_TRUE(ci_getStringValue(string) == string->valuestring);
    TEST_ASSERT_NULL(ci_getStringValue(number));
    TEST_ASSERT_NULL(ci_getStringValue(NULL));

    ci_delete(number);
    ci_delete(string);
}

static void cci_get_number_value_should_get_a_number(void)
{
    ci *string = ci_createString("test");
    ci *number = ci_createNumber(1);

    TEST_ASSERT_EQUAL_DOUBLE(ci_getNumberValue(number), number->valuedouble);
    TEST_ASSERT_DOUBLE_IS_NAN(ci_getNumberValue(string));
    TEST_ASSERT_DOUBLE_IS_NAN(ci_getNumberValue(NULL));

    ci_delete(number);
    ci_delete(string);
}

static void cci_create_string_reference_should_create_a_string_reference(void)
{
    const char *string = "I am a string!";

    ci *string_reference = ci_createStringReference(string);
    TEST_ASSERT_TRUE(string_reference->valuestring == string);
    TEST_ASSERT_EQUAL_INT(ci_IsReference | ci_String, string_reference->type);

    ci_delete(string_reference);
}

static void cci_create_object_reference_should_create_an_object_reference(void)
{
    ci *number_reference = NULL;
    ci *number_object = ci_createObject();
    ci *number = ci_createNumber(42);
    const char key[] = "number";

    TEST_ASSERT_TRUE(ci_isNumber(number));
    TEST_ASSERT_TRUE(ci_isObject(number_object));
    ci_addItemToObjectCS(number_object, key, number);

    number_reference = ci_createObjectReference(number);
    TEST_ASSERT_TRUE(number_reference->child == number);
    TEST_ASSERT_EQUAL_INT(ci_Object | ci_IsReference, number_reference->type);

    ci_delete(number_object);
    ci_delete(number_reference);
}

static void cci_create_array_reference_should_create_an_array_reference(void)
{
    ci *number_reference = NULL;
    ci *number_array = ci_createArray();
    ci *number = ci_createNumber(42);

    TEST_ASSERT_TRUE(ci_isNumber(number));
    TEST_ASSERT_TRUE(ci_isArray(number_array));
    ci_addItemToArray(number_array, number);

    number_reference = ci_createArrayReference(number);
    TEST_ASSERT_TRUE(number_reference->child == number);
    TEST_ASSERT_EQUAL_INT(ci_Array | ci_IsReference, number_reference->type);

    ci_delete(number_array);
    ci_delete(number_reference);
}

static void cci_add_item_to_object_or_array_should_not_add_itself(void)
{
    ci *object = ci_createObject();
    ci *array = ci_createArray();
    ci_bool flag = false;

    flag = ci_addItemToObject(object, "key", object);
    TEST_ASSERT_FALSE_MESSAGE(flag, "add an object to itself should fail");

    flag = ci_addItemToArray(array, array);
    TEST_ASSERT_FALSE_MESSAGE(flag, "add an array to itself should fail");

    ci_delete(object);
    ci_delete(array);
}

static void cci_add_item_to_object_should_not_use_after_free_when_string_is_aliased(void)
{
    ci *object = ci_createObject();
    ci *number = ci_createNumber(42);
    char *name = (char *)ci_strdup((const unsigned char *)"number", &global_hooks);

    TEST_ASSERT_NOT_NULL(object);
    TEST_ASSERT_NOT_NULL(number);
    TEST_ASSERT_NOT_NULL(name);

    number->string = name;

    /* The following should not have a use after free
     * that would show up in valgrind or with AddressSanitizer */
    ci_addItemToObject(object, number->string, number);

    ci_delete(object);
}

static void cci_delete_item_from_array_should_not_broken_list_structure(void)
{
    const char expected_ci1[] = "{\"rd\":[{\"a\":\"123\"}]}";
    const char expected_ci2[] = "{\"rd\":[{\"a\":\"123\"},{\"b\":\"456\"}]}";
    const char expected_ci3[] = "{\"rd\":[{\"b\":\"456\"}]}";
    char *str1 = NULL;
    char *str2 = NULL;
    char *str3 = NULL;

    ci *root = ci_parse("{}");

    ci *array = ci_addArrayToObject(root, "rd");
    ci *item1 = ci_parse("{\"a\":\"123\"}");
    ci *item2 = ci_parse("{\"b\":\"456\"}");

    ci_addItemToArray(array, item1);
    str1 = ci_printUnformatted(root);
    TEST_ASSERT_EQUAL_STRING(expected_ci1, str1);
    free(str1);

    ci_addItemToArray(array, item2);
    str2 = ci_printUnformatted(root);
    TEST_ASSERT_EQUAL_STRING(expected_ci2, str2);
    free(str2);

    /* this should not broken list structure */
    ci_deleteItemFromArray(array, 0);
    str3 = ci_printUnformatted(root);
    TEST_ASSERT_EQUAL_STRING(expected_ci3, str3);
    free(str3);

    ci_delete(root);
}

static void cci_set_valuestring_to_object_should_not_leak_memory(void)
{
    ci *root = ci_parse("{}");
    const char *stringvalue = "valuestring could be changed safely";
    const char *reference_valuestring = "reference item should be freed by yourself";
    const char *short_valuestring = "shorter valuestring";
    const char *long_valuestring = "new valuestring which much longer than previous should be changed safely";
    ci *item1 = ci_createString(stringvalue);
    ci *item2 = ci_createStringReference(reference_valuestring);
    char *ptr1 = NULL;
    char *return_value = NULL;

    ci_addItemToObject(root, "one", item1);
    ci_addItemToObject(root, "two", item2);

    ptr1 = item1->valuestring;
    return_value = ci_setValuestring(ci_getObjectItem(root, "one"), short_valuestring);
    TEST_ASSERT_NOT_NULL(return_value);
    TEST_ASSERT_EQUAL_PTR_MESSAGE(ptr1, return_value, "new valuestring shorter than old should not reallocate memory");
    TEST_ASSERT_EQUAL_STRING(short_valuestring, ci_getObjectItem(root, "one")->valuestring);

    /* we needn't to free the original valuestring manually */
    ptr1 = item1->valuestring;
    return_value = ci_setValuestring(ci_getObjectItem(root, "one"), long_valuestring);
    TEST_ASSERT_NOT_NULL(return_value);
    TEST_ASSERT_NOT_EQUAL_MESSAGE(ptr1, return_value, "new valuestring longer than old should reallocate memory")
    TEST_ASSERT_EQUAL_STRING(long_valuestring, ci_getObjectItem(root, "one")->valuestring);

    return_value = ci_setValuestring(ci_getObjectItem(root, "two"), long_valuestring);
    TEST_ASSERT_NULL_MESSAGE(return_value, "valuestring of reference object should not be changed");
    TEST_ASSERT_EQUAL_STRING(reference_valuestring, ci_getObjectItem(root, "two")->valuestring);

    ci_delete(root);
}

static void cci_set_bool_value_must_not_break_objects(void)
{
    ci *bobj, *sobj, *oobj, *refobj = NULL;

    TEST_ASSERT_TRUE((ci_setBoolValue(refobj, 1) == ci_Invalid));

    bobj = ci_createFalse();
    TEST_ASSERT_TRUE(ci_isFalse(bobj));
    TEST_ASSERT_TRUE((ci_setBoolValue(bobj, 1) == ci_True));
    TEST_ASSERT_TRUE(ci_isTrue(bobj));
    ci_setBoolValue(bobj, 1);
    TEST_ASSERT_TRUE(ci_isTrue(bobj));
    TEST_ASSERT_TRUE((ci_setBoolValue(bobj, 0) == ci_False));
    TEST_ASSERT_TRUE(ci_isFalse(bobj));
    ci_setBoolValue(bobj, 0);
    TEST_ASSERT_TRUE(ci_isFalse(bobj));

    sobj = ci_createString("test");
    TEST_ASSERT_TRUE(ci_isString(sobj));
    ci_setBoolValue(sobj, 1);
    TEST_ASSERT_TRUE(ci_isString(sobj));
    ci_setBoolValue(sobj, 0);
    TEST_ASSERT_TRUE(ci_isString(sobj));

    oobj = ci_createObject();
    TEST_ASSERT_TRUE(ci_isObject(oobj));
    ci_setBoolValue(oobj, 1);
    TEST_ASSERT_TRUE(ci_isObject(oobj));
    ci_setBoolValue(oobj, 0);
    TEST_ASSERT_TRUE(ci_isObject(oobj));

    refobj = ci_createStringReference("conststring");
    TEST_ASSERT_TRUE(ci_isString(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_setBoolValue(refobj, 1);
    TEST_ASSERT_TRUE(ci_isString(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_setBoolValue(refobj, 0);
    TEST_ASSERT_TRUE(ci_isString(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_delete(refobj);

    refobj = ci_createObjectReference(oobj);
    TEST_ASSERT_TRUE(ci_isObject(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_setBoolValue(refobj, 1);
    TEST_ASSERT_TRUE(ci_isObject(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_setBoolValue(refobj, 0);
    TEST_ASSERT_TRUE(ci_isObject(refobj));
    TEST_ASSERT_TRUE(refobj->type & ci_IsReference);
    ci_delete(refobj);

    ci_delete(oobj);
    ci_delete(bobj);
    ci_delete(sobj);
}

int CI_CDECL main(void)
{
    UNITY_BEGIN();

    RUN_TEST(cci_Array_foreach_should_loop_over_arrays);
    RUN_TEST(cci_Array_foreach_should_not_dereference_null_pointer);
    RUN_TEST(cci_get_object_item_should_get_object_items);
    RUN_TEST(cci_get_object_item_case_sensitive_should_get_object_items);
    RUN_TEST(cci_get_object_item_should_not_crash_with_array);
    RUN_TEST(cci_get_object_item_case_sensitive_should_not_crash_with_array);
    RUN_TEST(typecheck_functions_should_check_type);
    RUN_TEST(cci_should_not_parse_to_deeply_nested_cis);
    RUN_TEST(cci_should_not_follow_too_deep_circular_references);
    RUN_TEST(cci_set_number_value_should_set_numbers);
    RUN_TEST(cci_detach_item_via_pointer_should_detach_items);
    RUN_TEST(cci_detach_item_via_pointer_should_return_null_if_item_prev_is_null);
    RUN_TEST(cci_replace_item_via_pointer_should_replace_items);
    RUN_TEST(cci_replace_item_in_object_should_preserve_name);
    RUN_TEST(cci_functions_should_not_crash_with_null_pointers);
    RUN_TEST(cci_set_valuestring_should_return_null_if_strings_overlap);
    RUN_TEST(ensure_should_fail_on_failed_realloc);
    RUN_TEST(skip_utf8_bom_should_skip_bom);
    RUN_TEST(skip_utf8_bom_should_not_skip_bom_if_not_at_beginning);
    RUN_TEST(cci_get_string_value_should_get_a_string);
    RUN_TEST(cci_get_number_value_should_get_a_number);
    RUN_TEST(cci_create_string_reference_should_create_a_string_reference);
    RUN_TEST(cci_create_object_reference_should_create_an_object_reference);
    RUN_TEST(cci_create_array_reference_should_create_an_array_reference);
    RUN_TEST(cci_add_item_to_object_or_array_should_not_add_itself);
    RUN_TEST(cci_add_item_to_object_should_not_use_after_free_when_string_is_aliased);
    RUN_TEST(cci_delete_item_from_array_should_not_broken_list_structure);
    RUN_TEST(cci_set_valuestring_to_object_should_not_leak_memory);
    RUN_TEST(cci_set_bool_value_must_not_break_objects);

    return UNITY_END();
}
