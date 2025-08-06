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

#ifndef ci_Utils__h
#define ci_Utils__h

#ifdef __cplusplus
extern "C"
{
#endif

#include "ci.h"

/* Implement RFC6901 (https://tools.ietf.org/html/rfc6901) CI Pointer spec. */
CI_PUBLIC(ci *) ciUtils_GetPointer(ci * const object, const char *pointer);
CI_PUBLIC(ci *) ciUtils_GetPointerCaseSensitive(ci * const object, const char *pointer);

/* Implement RFC6902 (https://tools.ietf.org/html/rfc6902) CI Patch spec. */
/* NOTE: This modifies objects in 'from' and 'to' by sorting the elements by their key */
CI_PUBLIC(ci *) ciUtils_GeneratePatches(ci * const from, ci * const to);
CI_PUBLIC(ci *) ciUtils_GeneratePatchesCaseSensitive(ci * const from, ci * const to);
/* Utility for generating patch array entries. */
CI_PUBLIC(void) ciUtils_AddPatchToArray(ci * const array, const char * const operation, const char * const path, const ci * const value);
/* Returns 0 for success. */
CI_PUBLIC(int) ciUtils_ApplyPatches(ci * const object, const ci * const patches);
CI_PUBLIC(int) ciUtils_ApplyPatchesCaseSensitive(ci * const object, const ci * const patches);

/*
// Note that ApplyPatches is NOT atomic on failure. To implement an atomic ApplyPatches, use:
//int ciUtils_AtomicApplyPatches(ci **object, ci *patches)
//{
//    ci *modme = ci_Duplicate(*object, 1);
//    int error = ciUtils_ApplyPatches(modme, patches);
//    if (!error)
//    {
//        ci_Delete(*object);
//        *object = modme;
//    }
//    else
//    {
//        ci_Delete(modme);
//    }
//
//    return error;
//}
// Code not added to library since this strategy is a LOT slower.
*/

/* Implement RFC7386 (https://tools.ietf.org/html/rfc7396) CI Merge Patch spec. */
/* target will be modified by patch. return value is new ptr for target. */
CI_PUBLIC(ci *) ciUtils_MergePatch(ci *target, const ci * const patch);
CI_PUBLIC(ci *) ciUtils_MergePatchCaseSensitive(ci *target, const ci * const patch);
/* generates a patch to move from -> to */
/* NOTE: This modifies objects in 'from' and 'to' by sorting the elements by their key */
CI_PUBLIC(ci *) ciUtils_GenerateMergePatch(ci * const from, ci * const to);
CI_PUBLIC(ci *) ciUtils_GenerateMergePatchCaseSensitive(ci * const from, ci * const to);

/* Given a root object and a target object, construct a pointer from one to the other. */
CI_PUBLIC(char *) ciUtils_FindPointerFromObjectTo(const ci * const object, const ci * const target);

/* Sorts the members of the object into alphabetical order. */
CI_PUBLIC(void) ciUtils_SortObject(ci * const object);
CI_PUBLIC(void) ciUtils_SortObjectCaseSensitive(ci * const object);

#ifdef __cplusplus
}
#endif

#endif
