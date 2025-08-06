# ci

Ultralightweight CI parser in ANSI C.

## Table of contents
* [License](#license)
* [Usage](#usage)
  * [Welcome to ci](#welcome-to-cci)
  * [Building](#building)
    * [Copying the source](#copying-the-source)
    * [CMake](#cmake)
    * [Makefile](#makefile)
    * [Meson](#meson)
    * [Vcpkg](#Vcpkg)
  * [Including ci](#including-cci)
  * [Data Structure](#data-structure)
  * [Working with the data structure](#working-with-the-data-structure)
    * [Basic types](#basic-types)
    * [Arrays](#arrays)
    * [Objects](#objects)
  * [Parsing CI](#parsing-ci)
  * [Printing CI](#printing-ci)
  * [Example](#example)
    * [Printing](#printing)
    * [Parsing](#parsing)
  * [Caveats](#caveats)
    * [Zero Character](#zero-character)
    * [Character Encoding](#character-encoding)
    * [C Standard](#c-standard)
    * [Floating Point Numbers](#floating-point-numbers)
    * [Deep Nesting Of Arrays And Objects](#deep-nesting-of-arrays-and-objects)
    * [Thread Safety](#thread-safety)
    * [Case Sensitivity](#case-sensitivity)
    * [Duplicate Object Members](#duplicate-object-members)
  * [Enjoy ci!](#enjoy-cci)

## License

MIT License

>  Copyright (c) 2009-2017 Dave Gamble and ci contributors
>
>  Permission is hereby granted, free of charge, to any person obtaining a copy
>  of this software and associated documentation files (the "Software"), to deal
>  in the Software without restriction, including without limitation the rights
>  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
>  copies of the Software, and to permit persons to whom the Software is
>  furnished to do so, subject to the following conditions:
>
>  The above copyright notice and this permission notice shall be included in
>  all copies or substantial portions of the Software.
>
>  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
>  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
>  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
>  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
>  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
>  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
>  THE SOFTWARE.

## Usage

### Welcome to ci.

ci aims to be the dumbest possible parser that you can get your job done with.
It's a single file of C, and a single header file.

CI is described best here: http://www.ci.org/
It's like XML, but fat-free. You use it to move data around, store things, or just
generally represent your program's state.

As a library, ci exists to take away as much legwork as it can, but not get in your way.
As a point of pragmatism (i.e. ignoring the truth), I'm going to say that you can use it
in one of two modes: Auto and Manual. Let's have a quick run-through.

I lifted some CI from this page: http://www.ci.org/fatfree.html
That page inspired me to write ci, which is a parser that tries to share the same
philosophy as CI itself. Simple, dumb, out of the way.

### Building

There are several ways to incorporate ci into your project.

#### copying the source

Because the entire library is only one C file and one header file, you can just copy `ci.h` and `ci.c` to your projects source and start using it.

ci is written in ANSI C (C89) in order to support as many platforms and compilers as possible.

#### CMake

With CMake, ci supports a full blown build system. This way you get the most features. CMake with an equal or higher version than 2.8.5 is supported. With CMake it is recommended to do an out of tree build, meaning the compiled files are put in a directory separate from the source files. So in order to build ci with CMake on a Unix platform, make a `build` directory and run CMake inside it.

```
mkdir build
cd build
cmake ..
```

This will create a Makefile and a bunch of other files. You can then compile it:

```
make
```

And install it with `make install` if you want. By default it installs the headers `/usr/local/include/cci` and the libraries to `/usr/local/lib`. It also installs files for pkg-config to make it easier to detect and use an existing installation of CMake. And it installs CMake config files, that can be used by other CMake based projects to discover the library.

You can change the build process with a list of different options that you can pass to CMake. Turn them on with `On` and off with `Off`:

* `-DENABLE_CI_TEST=On`: Enable building the tests. (on by default)
* `-DENABLE_CI_UTILS=On`: Enable building ci_Utils. (off by default)
* `-DENABLE_TARGET_EXPORT=On`: Enable the export of CMake targets. Turn off if it makes problems. (on by default)
* `-DENABLE_CUSTOM_COMPILER_FLAGS=On`: Enable custom compiler flags (currently for Clang, GCC and MSVC). Turn off if it makes problems. (on by default)
* `-DENABLE_VALGRIND=On`: Run tests with [valgrind](http://valgrind.org). (off by default)
* `-DENABLE_SANITIZERS=On`: Compile ci with [AddressSanitizer](https://github.com/google/sanitizers/wiki/AddressSanitizer) and [UndefinedBehaviorSanitizer](https://clang.llvm.org/docs/UndefinedBehaviorSanitizer.html) enabled (if possible). (off by default)
* `-DENABLE_SAFE_STACK`: Enable the [SafeStack](https://clang.llvm.org/docs/SafeStack.html) instrumentation pass. Currently only works with the Clang compiler. (off by default)
* `-DBUILD_SHARED_LIBS=On`: Build the shared libraries. (on by default)
* `-DBUILD_SHARED_AND_STATIC_LIBS=On`: Build both shared and static libraries. (off by default)
* `-DCMAKE_INSTALL_PREFIX=/usr`: Set a prefix for the installation.
* `-DENABLE_LOCALES=On`: Enable the usage of localeconv method. ( on by default )
* `-DCI_OVERRIDE_BUILD_SHARED_LIBS=On`: Enable overriding the value of `BUILD_SHARED_LIBS` with `-DCI_BUILD_SHARED_LIBS`.
* `-DENABLE_CI_VERSION_SO`: Enable ci so version. ( on by default )

If you are packaging ci for a distribution of Linux, you would probably take these steps for example:
```
mkdir build
cd build
cmake .. -DENABLE_CI_UTILS=On -DENABLE_CI_TEST=Off -DCMAKE_INSTALL_PREFIX=/usr
make
make DESTDIR=$pkgdir install
```

On Windows CMake is usually used to create a Visual Studio solution file by running it inside the Developer Command Prompt for Visual Studio, for exact steps follow the official documentation from CMake and Microsoft and use the online search engine of your choice. The descriptions of the the options above still generally apply, although not all of them work on Windows.

#### Makefile

**NOTE:** This Method is deprecated. Use CMake if at all possible. Makefile support is limited to fixing bugs.

If you don't have CMake available, but still have GNU make. You can use the makefile to build ci:

Run this command in the directory with the source code and it will automatically compile static and shared libraries and a little test program (not the full test suite).

```
make all
```

If you want, you can install the compiled library to your system using `make install`. By default it will install the headers in `/usr/local/include/cci` and the libraries in `/usr/local/lib`. But you can change this behavior by setting the `PREFIX` and `DESTDIR` variables: `make PREFIX=/usr DESTDIR=temp install`. And uninstall them with: `make PREFIX=/usr DESTDIR=temp uninstall`.

#### Meson

To make cci work in a project using meson, the libcci dependency has to be included:

```meson
project('c-ci-example', 'c')

cci = dependency('libcci')

example = executable(
    'example',
    'example.c',
    dependencies: [cci],
)
```


#### Vcpkg

You can download and install ci using the [vcpkg](https://github.com/Microsoft/vcpkg) dependency manager:
```
git clone https://github.com/Microsoft/vcpkg.git
cd vcpkg
./bootstrap-vcpkg.sh
./vcpkg integrate install
vcpkg install cci
```

The ci port in vcpkg is kept up to date by Microsoft team members and community contributors. If the version is out of date, please [create an issue or pull request](https://github.com/Microsoft/vcpkg) on the vcpkg repository.

### Including ci

If you installed it via CMake or the Makefile, you can include ci like this:

```c
#include <cci/ci.h>
```

### Data Structure

ci represents CI data using the `ci` struct data type:

```c
/* The ci structure: */
typedef struct ci
{
    struct ci *next;
    struct ci *prev;
    struct ci *child;
    int type;
    char *valuestring;
    /* writing to valueint is DEPRECATED, use ci_setNumberValue instead */
    int valueint;
    double valuedouble;
    char *string;
} ci;
```

An item of this type represents a CI value. The type is stored in `type` as a bit-flag (**this means that you cannot find out the type by just comparing the value of `type`**).

To check the type of an item, use the corresponding `ci_is...` function. It does a `NULL` check followed by a type check and returns a boolean value if the item is of this type.

The type can be one of the following:

* `ci_Invalid` (check with `ci_isInvalid`): Represents an invalid item that doesn't contain any value. You automatically have this type if you set the item to all zero bytes.
* `ci_False` (check with `ci_isFalse`): Represents a `false` boolean value. You can also check for boolean values in general with `ci_isBool`.
* `ci_True` (check with `ci_isTrue`): Represents a `true` boolean value. You can also check for boolean values in general with `ci_isBool`.
* `ci_NULL` (check with `ci_isNull`): Represents a `null` value.
* `ci_Number` (check with `ci_isNumber`): Represents a number value. The value is stored as a double in `valuedouble` and also in `valueint`. If the number is outside of the range of an integer, `INT_MAX` or `INT_MIN` are used for `valueint`.
* `ci_String` (check with `ci_isString`): Represents a string value. It is stored in the form of a zero terminated string in `valuestring`.
* `ci_Array` (check with `ci_isArray`): Represent an array value. This is implemented by pointing `child` to a linked list of `ci` items that represent the values in the array. The elements are linked together using `next` and `prev`, where the first element has `prev.next == NULL` and the last element `next == NULL`.
* `ci_Object` (check with `ci_isObject`): Represents an object value. Objects are stored same way as an array, the only difference is that the items in the object store their keys in `string`.
* `ci_Raw` (check with `ci_isRaw`): Represents any kind of CI that is stored as a zero terminated array of characters in `valuestring`. This can be used, for example, to avoid printing the same static CI over and over again to save performance. ci will never create this type when parsing. Also note that ci doesn't check if it is valid CI.

Additionally there are the following two flags:

* `ci_IsReference`: Specifies that the item that `child` points to and/or `valuestring` is not owned by this item, it is only a reference. So `ci_delete` and other functions will only deallocate this item, not its `child`/`valuestring`.
* `ci_StringIsConst`: This means that `string` points to a constant string. This means that `ci_delete` and other functions will not try to deallocate `string`.

### Working with the data structure

For every value type there is a `ci_create...` function that can be used to create an item of that type.
All of these will allocate a `ci` struct that can later be deleted with `ci_delete`.
Note that you have to delete them at some point, otherwise you will get a memory leak.  
**Important**: If you have added an item to an array or an object already, you **mustn't** delete it with `ci_delete`. Adding it to an array or object transfers its ownership so that when that array or object is deleted, 
it gets deleted as well. You also could use `ci_setValuestring` to change a `ci_String`'s `valuestring`, and you needn't to free the previous `valuestring` manually.

#### Basic types

* **null** is created with `ci_createNull`
* **booleans** are created with `ci_createTrue`, `ci_createFalse` or `ci_createBool`
* **numbers** are created with `ci_createNumber`. This will set both `valuedouble` and `valueint`. If the number is outside of the range of an integer, `INT_MAX` or `INT_MIN` are used for `valueint`
* **strings** are created with `ci_createString` (copies the string) or with `ci_createStringReference` (directly points to the string. This means that `valuestring` won't be deleted by `ci_delete` and you are responsible for its lifetime, useful for constants)

#### Arrays

You can create an empty array with `ci_createArray`. `ci_createArrayReference` can be used to create an array that doesn't "own" its content, so its content doesn't get deleted by `ci_delete`.

To add items to an array, use `ci_addItemToArray` to append items to the end.
Using `ci_addItemReferenceToArray` an element can be added as a reference to another item, array or string. This means that `ci_delete` will not delete that items `child` or `valuestring` properties, so no double frees are occurring if they are already used elsewhere.
To insert items in the middle, use `ci_insertItemInArray`. It will insert an item at the given 0 based index and shift all the existing items to the right.

If you want to take an item out of an array at a given index and continue using it, use `ci_detachItemFromArray`, it will return the detached item, so be sure to assign it to a pointer, otherwise you will have a memory leak.

Deleting items is done with `ci_deleteItemFromArray`. It works like `ci_detachItemFromArray`, but deletes the detached item via `ci_delete`.

You can also replace an item in an array in place. Either with `ci_replaceItemInArray` using an index or with `ci_replaceItemViaPointer` given a pointer to an element. `ci_replaceItemViaPointer` will return `0` if it fails. What this does internally is to detach the old item, delete it and insert the new item in its place.

To get the size of an array, use `ci_getArraySize`. Use `ci_getArrayItem` to get an element at a given index.

Because an array is stored as a linked list, iterating it via index is inefficient (`O(n²)`), so you can iterate over an array using the `ci_ArrayForEach` macro in `O(n)` time complexity.

#### Objects

You can create an empty object with `ci_createObject`. `ci_createObjectReference` can be used to create an object that doesn't "own" its content, so its content doesn't get deleted by `ci_delete`.

To add items to an object, use `ci_addItemToObject`. Use `ci_addItemToObjectCS` to add an item to an object with a name that is a constant or reference (key of the item, `string` in the `ci` struct), so that it doesn't get freed by `ci_delete`.
Using `ci_addItemReferenceToArray` an element can be added as a reference to another object, array or string. This means that `ci_delete` will not delete that items `child` or `valuestring` properties, so no double frees are occurring if they are already used elsewhere.

If you want to take an item out of an object, use `ci_detachItemFromObjectCaseSensitive`, it will return the detached item, so be sure to assign it to a pointer, otherwise you will have a memory leak.

Deleting items is done with `ci_deleteItemFromObjectCaseSensitive`. It works like `ci_detachItemFromObjectCaseSensitive` followed by `ci_delete`.

You can also replace an item in an object in place. Either with `ci_replaceItemInObjectCaseSensitive` using a key or with `ci_replaceItemViaPointer` given a pointer to an element. `ci_replaceItemViaPointer` will return `0` if it fails. What this does internally is to detach the old item, delete it and insert the new item in its place.

To get the size of an object, you can use `ci_getArraySize`, this works because internally objects are stored as arrays.

If you want to access an item in an object, use `ci_getObjectItemCaseSensitive`.

To iterate over an object, you can use the `ci_ArrayForEach` macro the same way as for arrays.

ci also provides convenient helper functions for quickly creating a new item and adding it to an object, like `ci_addNullToObject`. They return a pointer to the new item or `NULL` if they failed.

### Parsing CI

Given some CI in a zero terminated string, you can parse it with `ci_parse`.

```c
ci *ci = ci_parse(string);
```

Given some CI in a string (whether zero terminated or not), you can parse it with `ci_parseWithLength`.

```c
ci *ci = ci_parseWithLength(string, buffer_length);
```

It will parse the CI and allocate a tree of `ci` items that represents it. Once it returns, you are fully responsible for deallocating it after use with `ci_delete`.

The allocator used by `ci_parse` is `malloc` and `free` by default but can be changed (globally) with `ci_initHooks`.

If an error occurs a pointer to the position of the error in the input string can be accessed using `ci_getErrorPtr`. Note though that this can produce race conditions in multithreading scenarios, in that case it is better to use `ci_parseWithOpts` with `return_parse_end`.
By default, characters in the input string that follow the parsed CI will not be considered as an error.

If you want more options, use `ci_parseWithOpts(const char *value, const char **return_parse_end, ci_bool require_null_terminated)`.
`return_parse_end` returns a pointer to the end of the CI in the input string or the position that an error occurs at (thereby replacing `ci_getErrorPtr` in a thread safe way). `require_null_terminated`, if set to `1` will make it an error if the input string contains data after the CI.

If you want more options giving buffer length, use `ci_parseWithLengthOpts(const char *value, size_t buffer_length, const char **return_parse_end, ci_bool require_null_terminated)`.

### Printing CI

Given a tree of `ci` items, you can print them as a string using `ci_print`.

```c
char *string = ci_print(ci);
```

It will allocate a string and print a CI representation of the tree into it. Once it returns, you are fully responsible for deallocating it after use with your allocator. (usually `free`, depends on what has been set with `ci_initHooks`).

`ci_print` will print with whitespace for formatting. If you want to print without formatting, use `ci_printUnformatted`.

If you have a rough idea of how big your resulting string will be, you can use `ci_printBuffered(const ci *item, int prebuffer, ci_bool fmt)`. `fmt` is a boolean to turn formatting with whitespace on and off. `prebuffer` specifies the first buffer size to use for printing. `ci_print` currently uses 256 bytes for its first buffer size. Once printing runs out of space, a new buffer is allocated and the old gets copied over before printing is continued.

These dynamic buffer allocations can be completely avoided by using `ci_printPreallocated(ci *item, char *buffer, const int length, const ci_bool format)`. It takes a buffer to a pointer to print to and its length. If the length is reached, printing will fail and it returns `0`. In case of success, `1` is returned. Note that you should provide 5 bytes more than is actually needed, because ci is not 100% accurate in estimating if the provided memory is enough.

### Example

In this example we want to build and parse the following CI:

```ci
{
    "name": "Awesome 4K",
    "resolutions": [
        {
            "width": 1280,
            "height": 720
        },
        {
            "width": 1920,
            "height": 1080
        },
        {
            "width": 3840,
            "height": 2160
        }
    ]
}
```

#### Printing

Let's build the above CI and print it to a string:

```c
//create a monitor with a list of supported resolutions
//NOTE: Returns a heap allocated string, you are required to free it after use.
char *create_monitor(void)
{
    const unsigned int resolution_numbers[3][2] = {
        {1280, 720},
        {1920, 1080},
        {3840, 2160}
    };
    char *string = NULL;
    ci *name = NULL;
    ci *resolutions = NULL;
    ci *resolution = NULL;
    ci *width = NULL;
    ci *height = NULL;
    size_t index = 0;

    ci *monitor = ci_createObject();
    if (monitor == NULL)
    {
        goto end;
    }

    name = ci_createString("Awesome 4K");
    if (name == NULL)
    {
        goto end;
    }
    /* after creation was successful, immediately add it to the monitor,
     * thereby transferring ownership of the pointer to it */
    ci_addItemToObject(monitor, "name", name);

    resolutions = ci_createArray();
    if (resolutions == NULL)
    {
        goto end;
    }
    ci_addItemToObject(monitor, "resolutions", resolutions);

    for (index = 0; index < (sizeof(resolution_numbers) / (2 * sizeof(int))); ++index)
    {
        resolution = ci_createObject();
        if (resolution == NULL)
        {
            goto end;
        }
        ci_addItemToArray(resolutions, resolution);

        width = ci_createNumber(resolution_numbers[index][0]);
        if (width == NULL)
        {
            goto end;
        }
        ci_addItemToObject(resolution, "width", width);

        height = ci_createNumber(resolution_numbers[index][1]);
        if (height == NULL)
        {
            goto end;
        }
        ci_addItemToObject(resolution, "height", height);
    }

    string = ci_print(monitor);
    if (string == NULL)
    {
        fprintf(stderr, "Failed to print monitor.\n");
    }

end:
    ci_delete(monitor);
    return string;
}
```

Alternatively we can use the `ci_add...ToObject` helper functions to make our lives a little easier:

```c
//NOTE: Returns a heap allocated string, you are required to free it after use.
char *create_monitor_with_helpers(void)
{
    const unsigned int resolution_numbers[3][2] = {
        {1280, 720},
        {1920, 1080},
        {3840, 2160}
    };
    char *string = NULL;
    ci *resolutions = NULL;
    size_t index = 0;

    ci *monitor = ci_createObject();

    if (ci_addStringToObject(monitor, "name", "Awesome 4K") == NULL)
    {
        goto end;
    }

    resolutions = ci_addArrayToObject(monitor, "resolutions");
    if (resolutions == NULL)
    {
        goto end;
    }

    for (index = 0; index < (sizeof(resolution_numbers) / (2 * sizeof(int))); ++index)
    {
        ci *resolution = ci_createObject();

        if (ci_addNumberToObject(resolution, "width", resolution_numbers[index][0]) == NULL)
        {
            goto end;
        }

        if (ci_addNumberToObject(resolution, "height", resolution_numbers[index][1]) == NULL)
        {
            goto end;
        }

        ci_addItemToArray(resolutions, resolution);
    }

    string = ci_print(monitor);
    if (string == NULL)
    {
        fprintf(stderr, "Failed to print monitor.\n");
    }

end:
    ci_delete(monitor);
    return string;
}
```

#### Parsing

In this example we will parse a CI in the above format and check if the monitor supports a Full HD resolution while printing some diagnostic output:

```c
/* return 1 if the monitor supports full hd, 0 otherwise */
int supports_full_hd(const char * const monitor)
{
    const ci *resolution = NULL;
    const ci *resolutions = NULL;
    const ci *name = NULL;
    int status = 0;
    ci *monitor_ci = ci_parse(monitor);
    if (monitor_ci == NULL)
    {
        const char *error_ptr = ci_getErrorPtr();
        if (error_ptr != NULL)
        {
            fprintf(stderr, "Error before: %s\n", error_ptr);
        }
        status = 0;
        goto end;
    }

    name = ci_getObjectItemCaseSensitive(monitor_ci, "name");
    if (ci_isString(name) && (name->valuestring != NULL))
    {
        printf("Checking monitor \"%s\"\n", name->valuestring);
    }

    resolutions = ci_getObjectItemCaseSensitive(monitor_ci, "resolutions");
    ci_ArrayForEach(resolution, resolutions)
    {
        ci *width = ci_getObjectItemCaseSensitive(resolution, "width");
        ci *height = ci_getObjectItemCaseSensitive(resolution, "height");

        if (!ci_isNumber(width) || !ci_isNumber(height))
        {
            status = 0;
            goto end;
        }

        if ((width->valuedouble == 1920) && (height->valuedouble == 1080))
        {
            status = 1;
            goto end;
        }
    }

end:
    ci_delete(monitor_ci);
    return status;
}
```

Note that there are no NULL checks except for the result of `ci_parse` because `ci_getObjectItemCaseSensitive` checks for `NULL` inputs already, so a `NULL` value is just propagated and `ci_isNumber` and `ci_isString` return `0` if the input is `NULL`.

### Caveats

#### Zero Character

ci doesn't support strings that contain the zero character `'\0'` or `\u0000`. This is impossible with the current API because strings are zero terminated.

#### Character Encoding

ci only supports UTF-8 encoded input. In most cases it doesn't reject invalid UTF-8 as input though, it just propagates it through as is. As long as the input doesn't contain invalid UTF-8, the output will always be valid UTF-8.

#### C Standard

ci is written in ANSI C (or C89, C90). If your compiler or C library doesn't follow this standard, correct behavior is not guaranteed.

NOTE: ANSI C is not C++ therefore it shouldn't be compiled with a C++ compiler. You can compile it with a C compiler and link it with your C++ code however. Although compiling with a C++ compiler might work, correct behavior is not guaranteed.

#### Floating Point Numbers

ci does not officially support any `double` implementations other than IEEE754 double precision floating point numbers. It might still work with other implementations but bugs with these will be considered invalid.

The maximum length of a floating point literal that ci supports is currently 63 characters.

#### Deep Nesting Of Arrays And Objects

ci doesn't support arrays and objects that are nested too deeply because this would result in a stack overflow. To prevent this ci limits the depth to `CI_NESTING_LIMIT` which is 1000 by default but can be changed at compile time.

#### Thread Safety

In general ci is **not thread safe**.

However it is thread safe under the following conditions:

* `ci_getErrorPtr` is never used (the `return_parse_end` parameter of `ci_parseWithOpts` can be used instead)
* `ci_initHooks` is only ever called before using ci in any threads.
* `setlocale` is never called before all calls to ci functions have returned.

#### Case Sensitivity

When ci was originally created, it didn't follow the CI standard and didn't make a distinction between uppercase and lowercase letters. If you want the correct, standard compliant, behavior, you need to use the `CaseSensitive` functions where available.

#### Duplicate Object Members

ci supports parsing and printing CI that contains objects that have multiple members with the same name. `ci_getObjectItemCaseSensitive` however will always only return the first one.

# Enjoy ci!

- Dave Gamble (original author)
- Max Bruckner and Alan Wang (current maintainer)
- and the other [ci contributors](CONTRIBUTORS.md)
