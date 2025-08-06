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

#ifndef ci__h
#define ci__h

#ifdef __cplusplus
extern "C"
{
#endif

#if !defined(__WINDOWS__) && (defined(WIN32) || defined(WIN64) || defined(_MSC_VER) || defined(_WIN32))
#define __WINDOWS__
#endif

#ifdef __WINDOWS__

/* When compiling for windows, we specify a specific calling convention to avoid issues where we are being called from a project with a different default calling convention.  For windows you have 3 define options:

CI_HIDE_SYMBOLS - Define this in the case where you don't want to ever dllexport symbols
CI_EXPORT_SYMBOLS - Define this on library build when you want to dllexport symbols (default)
CI_IMPORT_SYMBOLS - Define this if you want to dllimport symbol

For *nix builds that support visibility attribute, you can define similar behavior by

setting default visibility to hidden by adding
-fvisibility=hidden (for gcc)
or
-xldscope=hidden (for sun cc)
to CFLAGS

then using the CI_API_VISIBILITY flag to "export" the same symbols the way CI_EXPORT_SYMBOLS does

*/

#define CI_CDECL __cdecl
#define CI_STDCALL __stdcall

/* export symbols by default, this is necessary for copy pasting the C and header file */
#if !defined(CI_HIDE_SYMBOLS) && !defined(CI_IMPORT_SYMBOLS) && !defined(CI_EXPORT_SYMBOLS)
#define CI_EXPORT_SYMBOLS
#endif

#if defined(CI_HIDE_SYMBOLS)
#define CI_PUBLIC(type)   type CI_STDCALL
#elif defined(CI_EXPORT_SYMBOLS)
#define CI_PUBLIC(type)   __declspec(dllexport) type CI_STDCALL
#elif defined(CI_IMPORT_SYMBOLS)
#define CI_PUBLIC(type)   __declspec(dllimport) type CI_STDCALL
#endif
#else /* !__WINDOWS__ */
#define CI_CDECL
#define CI_STDCALL

#if (defined(__GNUC__) || defined(__SUNPRO_CC) || defined (__SUNPRO_C)) && defined(CI_API_VISIBILITY)
#define CI_PUBLIC(type)   __attribute__((visibility("default"))) type
#else
#define CI_PUBLIC(type) type
#endif
#endif

/* project version */
#define CI_VERSION_MAJOR 1
#define CI_VERSION_MINOR 7
#define CI_VERSION_PATCH 18

#include <stddef.h>

/* ci Types: */
#define ci_Invalid (0)
#define ci_False  (1 << 0)
#define ci_True   (1 << 1)
#define ci_NULL   (1 << 2)
#define ci_Number (1 << 3)
#define ci_String (1 << 4)
#define ci_Array  (1 << 5)
#define ci_Object (1 << 6)
#define ci_Raw    (1 << 7) /* raw ci */

#define ci_IsReference 256
#define ci_StringIsConst 512

/* The ci structure: */
typedef struct ci
{
    /* next/prev allow you to walk array/object chains. Alternatively, use GetArraySize/GetArrayItem/GetObjectItem */
    struct ci *next;
    struct ci *prev;
    /* An array or object item will have a child pointer pointing to a chain of the items in the array/object. */
    struct ci *child;

    /* The type of the item, as above. */
    int type;

    /* The item's string, if type==ci_String  and type == ci_Raw */
    char *valuestring;
    /* writing to valueint is DEPRECATED, use ci_setNumberValue instead */
    int valueint;
    /* The item's number, if type==ci_Number */
    double valuedouble;

    /* The item's name string, if this item is the child of, or is in the list of subitems of an object. */
    char *string;
} ci;

typedef struct ci_Hooks
{
      /* malloc/free are CDECL on Windows regardless of the default calling convention of the compiler, so ensure the hooks allow passing those functions directly. */
      void *(CI_CDECL *malloc_fn)(size_t sz);
      void (CI_CDECL *free_fn)(void *ptr);
} ci_Hooks;

typedef int ci_bool;

/* Limits how deeply nested arrays/objects can be before ci rejects to parse them.
 * This is to prevent stack overflows. */
#ifndef CI_NESTING_LIMIT
#define CI_NESTING_LIMIT 1000
#endif

/* Limits the length of circular references can be before ci rejects to parse them.
 * This is to prevent stack overflows. */
#ifndef CI_CIRCULAR_LIMIT
#define CI_CIRCULAR_LIMIT 10000
#endif

/* returns the version of ci as a string */
CI_PUBLIC(const char*) ci_Version(void);

/* Supply malloc, realloc and free functions to ci */
CI_PUBLIC(void) ci_initHooks(ci_Hooks* hooks);

/* Memory Management: the caller is always responsible to free the results from all variants of ci_parse (with ci_delete) and ci_print (with stdlib free, ci_Hooks.free_fn, or ci_free as appropriate). The exception is ci_printPreallocated, where the caller has full responsibility of the buffer. */
/* Supply a block of CI, and this returns a ci object you can interrogate. */
CI_PUBLIC(ci *) ci_parse(const char *value);
CI_PUBLIC(ci *) ci_parseWithLength(const char *value, size_t buffer_length);
/* ParseWithOpts allows you to require (and check) that the CI is null terminated, and to retrieve the pointer to the final byte parsed. */
/* If you supply a ptr in return_parse_end and parsing fails, then return_parse_end will contain a pointer to the error so will match ci_getErrorPtr(). */
CI_PUBLIC(ci *) ci_parseWithOpts(const char *value, const char **return_parse_end, ci_bool require_null_terminated);
CI_PUBLIC(ci *) ci_parseWithLengthOpts(const char *value, size_t buffer_length, const char **return_parse_end, ci_bool require_null_terminated);

/* Render a ci entity to text for transfer/storage. */
CI_PUBLIC(char *) ci_print(const ci *item);
/* Render a ci entity to text for transfer/storage without any formatting. */
CI_PUBLIC(char *) ci_printUnformatted(const ci *item);
/* Render a ci entity to text using a buffered strategy. prebuffer is a guess at the final size. guessing well reduces reallocation. fmt=0 gives unformatted, =1 gives formatted */
CI_PUBLIC(char *) ci_printBuffered(const ci *item, int prebuffer, ci_bool fmt);
/* Render a ci entity to text using a buffer already allocated in memory with given length. Returns 1 on success and 0 on failure. */
/* NOTE: ci is not always 100% accurate in estimating how much memory it will use, so to be safe allocate 5 bytes more than you actually need */
CI_PUBLIC(ci_bool) ci_printPreallocated(ci *item, char *buffer, const int length, const ci_bool format);
/* Delete a ci entity and all subentities. */
CI_PUBLIC(void) ci_delete(ci *item);

/* Returns the number of items in an array (or object). */
CI_PUBLIC(int) ci_getArraySize(const ci *array);
/* Retrieve item number "index" from array "array". Returns NULL if unsuccessful. */
CI_PUBLIC(ci *) ci_getArrayItem(const ci *array, int index);
/* Get item "string" from object. Case insensitive. */
CI_PUBLIC(ci *) ci_getObjectItem(const ci * const object, const char * const string);
CI_PUBLIC(ci *) ci_getObjectItemCaseSensitive(const ci * const object, const char * const string);
CI_PUBLIC(ci_bool) ci_HasObjectItem(const ci *object, const char *string);
/* For analysing failed parses. This returns a pointer to the parse error. You'll probably need to look a few chars back to make sense of it. Defined when ci_parse() returns 0. 0 when ci_parse() succeeds. */
CI_PUBLIC(const char *) ci_getErrorPtr(void);

/* Check item type and return its value */
CI_PUBLIC(char *) ci_getStringValue(const ci * const item);
CI_PUBLIC(double) ci_getNumberValue(const ci * const item);

/* These functions check the type of an item */
CI_PUBLIC(ci_bool) ci_isInvalid(const ci * const item);
CI_PUBLIC(ci_bool) ci_isFalse(const ci * const item);
CI_PUBLIC(ci_bool) ci_isTrue(const ci * const item);
CI_PUBLIC(ci_bool) ci_isBool(const ci * const item);
CI_PUBLIC(ci_bool) ci_isNull(const ci * const item);
CI_PUBLIC(ci_bool) ci_isNumber(const ci * const item);
CI_PUBLIC(ci_bool) ci_isString(const ci * const item);
CI_PUBLIC(ci_bool) ci_isArray(const ci * const item);
CI_PUBLIC(ci_bool) ci_isObject(const ci * const item);
CI_PUBLIC(ci_bool) ci_isRaw(const ci * const item);

/* These calls create a ci item of the appropriate type. */
CI_PUBLIC(ci *) ci_createNull(void);
CI_PUBLIC(ci *) ci_createTrue(void);
CI_PUBLIC(ci *) ci_createFalse(void);
CI_PUBLIC(ci *) ci_createBool(ci_bool boolean);
CI_PUBLIC(ci *) ci_createNumber(double num);
CI_PUBLIC(ci *) ci_createString(const char *string);
/* raw ci */
CI_PUBLIC(ci *) ci_createRaw(const char *raw);
CI_PUBLIC(ci *) ci_createArray(void);
CI_PUBLIC(ci *) ci_createObject(void);

/* Create a string where valuestring references a string so
 * it will not be freed by ci_delete */
CI_PUBLIC(ci *) ci_createStringReference(const char *string);
/* Create an object/array that only references it's elements so
 * they will not be freed by ci_delete */
CI_PUBLIC(ci *) ci_createObjectReference(const ci *child);
CI_PUBLIC(ci *) ci_createArrayReference(const ci *child);

/* These utilities create an Array of count items.
 * The parameter count cannot be greater than the number of elements in the number array, otherwise array access will be out of bounds.*/
CI_PUBLIC(ci *) ci_createIntArray(const int *numbers, int count);
CI_PUBLIC(ci *) ci_createFloatArray(const float *numbers, int count);
CI_PUBLIC(ci *) ci_createDoubleArray(const double *numbers, int count);
CI_PUBLIC(ci *) ci_createStringArray(const char *const *strings, int count);

/* Append item to the specified array/object. */
CI_PUBLIC(ci_bool) ci_addItemToArray(ci *array, ci *item);
CI_PUBLIC(ci_bool) ci_addItemToObject(ci *object, const char *string, ci *item);
/* Use this when string is definitely const (i.e. a literal, or as good as), and will definitely survive the ci object.
 * WARNING: When this function was used, make sure to always check that (item->type & ci_StringIsConst) is zero before
 * writing to `item->string` */
CI_PUBLIC(ci_bool) ci_addItemToObjectCS(ci *object, const char *string, ci *item);
/* Append reference to item to the specified array/object. Use this when you want to add an existing ci to a new ci, but don't want to corrupt your existing ci. */
CI_PUBLIC(ci_bool) ci_addItemReferenceToArray(ci *array, ci *item);
CI_PUBLIC(ci_bool) ci_addItemReferenceToObject(ci *object, const char *string, ci *item);

/* Remove/Detach items from Arrays/Objects. */
CI_PUBLIC(ci *) ci_detachItemViaPointer(ci *parent, ci * const item);
CI_PUBLIC(ci *) ci_detachItemFromArray(ci *array, int which);
CI_PUBLIC(void) ci_deleteItemFromArray(ci *array, int which);
CI_PUBLIC(ci *) ci_detachItemFromObject(ci *object, const char *string);
CI_PUBLIC(ci *) ci_detachItemFromObjectCaseSensitive(ci *object, const char *string);
CI_PUBLIC(void) ci_deleteItemFromObject(ci *object, const char *string);
CI_PUBLIC(void) ci_deleteItemFromObjectCaseSensitive(ci *object, const char *string);

/* Update array items. */
CI_PUBLIC(ci_bool) ci_insertItemInArray(ci *array, int which, ci *newitem); /* Shifts pre-existing items to the right. */
CI_PUBLIC(ci_bool) ci_replaceItemViaPointer(ci * const parent, ci * const item, ci * replacement);
CI_PUBLIC(ci_bool) ci_replaceItemInArray(ci *array, int which, ci *newitem);
CI_PUBLIC(ci_bool) ci_replaceItemInObject(ci *object,const char *string,ci *newitem);
CI_PUBLIC(ci_bool) ci_replaceItemInObjectCaseSensitive(ci *object,const char *string,ci *newitem);

/* Duplicate a ci item */
CI_PUBLIC(ci *) ci_duplicate(const ci *item, ci_bool recurse);
/* Duplicate will create a new, identical ci item to the one you pass, in new memory that will
 * need to be released. With recurse!=0, it will duplicate any children connected to the item.
 * The item->next and ->prev pointers are always zero on return from Duplicate. */
/* Recursively compare two ci items for equality. If either a or b is NULL or invalid, they will be considered unequal.
 * case_sensitive determines if object keys are treated case sensitive (1) or case insensitive (0) */
CI_PUBLIC(ci_bool) ci_compare(const ci * const a, const ci * const b, const ci_bool case_sensitive);

/* Minify a strings, remove blank characters(such as ' ', '\t', '\r', '\n') from strings.
 * The input pointer ci cannot point to a read-only address area, such as a string constant, 
 * but should point to a readable and writable address area. */
CI_PUBLIC(void) ci_minify(char *ci);

/* Helper functions for creating and adding items to an object at the same time.
 * They return the added item or NULL on failure. */
CI_PUBLIC(ci*) ci_addNullToObject(ci * const object, const char * const name);
CI_PUBLIC(ci*) ci_addTrueToObject(ci * const object, const char * const name);
CI_PUBLIC(ci*) ci_addFalseToObject(ci * const object, const char * const name);
CI_PUBLIC(ci*) ci_addBoolToObject(ci * const object, const char * const name, const ci_bool boolean);
CI_PUBLIC(ci*) ci_addNumberToObject(ci * const object, const char * const name, const double number);
CI_PUBLIC(ci*) ci_addStringToObject(ci * const object, const char * const name, const char * const string);
CI_PUBLIC(ci*) ci_addRawToObject(ci * const object, const char * const name, const char * const raw);
CI_PUBLIC(ci*) ci_addObjectToObject(ci * const object, const char * const name);
CI_PUBLIC(ci*) ci_addArrayToObject(ci * const object, const char * const name);

/* When assigning an integer value, it needs to be propagated to valuedouble too. */
#define ci_setIntValue(object, number) ((object) ? (object)->valueint = (object)->valuedouble = (number) : (number))
/* helper for the ci_setNumberValue macro */
CI_PUBLIC(double) ci_setNumberHelper(ci *object, double number);
#define ci_setNumberValue(object, number) ((object != NULL) ? ci_setNumberHelper(object, (double)number) : (number))
/* Change the valuestring of a ci_String object, only takes effect when type of object is ci_String */
CI_PUBLIC(char*) ci_setValuestring(ci *object, const char *valuestring);

/* If the object is not a boolean type this does nothing and returns ci_Invalid else it returns the new type*/
#define ci_setBoolValue(object, boolValue) ( \
    (object != NULL && ((object)->type & (ci_False|ci_True))) ? \
    (object)->type=((object)->type &(~(ci_False|ci_True)))|((boolValue)?ci_True:ci_False) : \
    ci_Invalid\
)

/* Macro for iterating over an array or object */
#define ci_ArrayForEach(element, array) for(element = (array != NULL) ? (array)->child : NULL; element != NULL; element = element->next)

/* malloc/free objects using the malloc/free functions that have been set with ci_initHooks */
CI_PUBLIC(void *) ci_malloc(size_t size);
CI_PUBLIC(void) ci_free(void *object);

#ifdef __cplusplus
}
#endif

#endif
