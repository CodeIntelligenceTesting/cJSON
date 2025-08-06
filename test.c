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
#include "ci.h"

/* Used by some code below as an example datatype. */
struct record
{
    const char *precision;
    double lat;
    double lon;
    const char *address;
    const char *city;
    const char *state;
    const char *zip;
    const char *country;
};


/* Create a bunch of objects as demonstration. */
static int print_preallocated(ci *root)
{
    /* declarations */
    char *out = NULL;
    char *buf = NULL;
    char *buf_fail = NULL;
    size_t len = 0;
    size_t len_fail = 0;

    /* formatted print */
    out = ci_print(root);

    /* create buffer to succeed */
    /* the extra 5 bytes are because of inaccuracies when reserving memory */
    len = strlen(out) + 5;
    buf = (char*)malloc(len);
    if (buf == NULL)
    {
        printf("Failed to allocate memory.\n");
        exit(1);
    }

    /* create buffer to fail */
    len_fail = strlen(out);
    buf_fail = (char*)malloc(len_fail);
    if (buf_fail == NULL)
    {
        printf("Failed to allocate memory.\n");
        exit(1);
    }

    /* Print to buffer */
    if (!ci_printPreallocated(root, buf, (int)len, 1)) {
        printf("ci_printPreallocated failed!\n");
        if (strcmp(out, buf) != 0) {
            printf("ci_printPreallocated not the same as ci_print!\n");
            printf("ci_print result:\n%s\n", out);
            printf("ci_printPreallocated result:\n%s\n", buf);
        }
        free(out);
        free(buf_fail);
        free(buf);
        return -1;
    }

    /* success */
    printf("%s\n", buf);

    /* force it to fail */
    if (ci_printPreallocated(root, buf_fail, (int)len_fail, 1)) {
        printf("ci_printPreallocated failed to show error with insufficient memory!\n");
        printf("ci_print result:\n%s\n", out);
        printf("ci_printPreallocated result:\n%s\n", buf_fail);
        free(out);
        free(buf_fail);
        free(buf);
        return -1;
    }

    free(out);
    free(buf_fail);
    free(buf);
    return 0;
}

/* Create a bunch of objects as demonstration. */
static void create_objects(void)
{
    /* declare a few. */
    ci *root = NULL;
    ci *fmt = NULL;
    ci *img = NULL;
    ci *thm = NULL;
    ci *fld = NULL;
    int i = 0;

    /* Our "days of the week" array: */
    const char *strings[7] =
    {
        "Sunday",
        "Monday",
        "Tuesday",
        "Wednesday",
        "Thursday",
        "Friday",
        "Saturday"
    };
    /* Our matrix: */
    int numbers[3][3] =
    {
        {0, -1, 0},
        {1, 0, 0},
        {0 ,0, 1}
    };
    /* Our "gallery" item: */
    int ids[4] = { 116, 943, 234, 38793 };
    /* Our array of "records": */
    struct record fields[2] =
    {
        {
            "zip",
            37.7668,
            -1.223959e+2,
            "",
            "SAN FRANCISCO",
            "CA",
            "94107",
            "US"
        },
        {
            "zip",
            37.371991,
            -1.22026e+2,
            "",
            "SUNNYVALE",
            "CA",
            "94085",
            "US"
        }
    };
    volatile double zero = 0.0;

    /* Here we construct some CI standards, from the CI site. */

    /* Our "Video" datatype: */
    root = ci_createObject();
    ci_addItemToObject(root, "name", ci_createString("Jack (\"Bee\") Nimble"));
    ci_addItemToObject(root, "format", fmt = ci_createObject());
    ci_addStringToObject(fmt, "type", "rect");
    ci_addNumberToObject(fmt, "width", 1920);
    ci_addNumberToObject(fmt, "height", 1080);
    ci_addFalseToObject (fmt, "interlace");
    ci_addNumberToObject(fmt, "frame rate", 24);

    /* Print to text */
    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);

    /* Our "days of the week" array: */
    root = ci_createStringArray(strings, 7);

    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);

    /* Our matrix: */
    root = ci_createArray();
    for (i = 0; i < 3; i++)
    {
        ci_addItemToArray(root, ci_createIntArray(numbers[i], 3));
    }

    /* ci_replaceItemInArray(root, 1, ci_createString("Replacement")); */

    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);

    /* Our "gallery" item: */
    root = ci_createObject();
    ci_addItemToObject(root, "Image", img = ci_createObject());
    ci_addNumberToObject(img, "Width", 800);
    ci_addNumberToObject(img, "Height", 600);
    ci_addStringToObject(img, "Title", "View from 15th Floor");
    ci_addItemToObject(img, "Thumbnail", thm = ci_createObject());
    ci_addStringToObject(thm, "Url", "http:/*www.example.com/image/481989943");
    ci_addNumberToObject(thm, "Height", 125);
    ci_addStringToObject(thm, "Width", "100");
    ci_addItemToObject(img, "IDs", ci_createIntArray(ids, 4));

    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);

    /* Our array of "records": */
    root = ci_createArray();
    for (i = 0; i < 2; i++)
    {
        ci_addItemToArray(root, fld = ci_createObject());
        ci_addStringToObject(fld, "precision", fields[i].precision);
        ci_addNumberToObject(fld, "Latitude", fields[i].lat);
        ci_addNumberToObject(fld, "Longitude", fields[i].lon);
        ci_addStringToObject(fld, "Address", fields[i].address);
        ci_addStringToObject(fld, "City", fields[i].city);
        ci_addStringToObject(fld, "State", fields[i].state);
        ci_addStringToObject(fld, "Zip", fields[i].zip);
        ci_addStringToObject(fld, "Country", fields[i].country);
    }

    /* ci_replaceItemInObject(ci_getArrayItem(root, 1), "City", ci_createIntArray(ids, 4)); */

    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);

    root = ci_createObject();
    ci_addNumberToObject(root, "number", 1.0 / zero);

    if (print_preallocated(root) != 0) {
        ci_delete(root);
        exit(EXIT_FAILURE);
    }
    ci_delete(root);
}

int CI_CDECL main(void)
{
    /* print the version */
    printf("Version: %s\n", ci_Version());

    /* Now some samplecode for building objects concisely: */
    create_objects();

    return 0;
}
