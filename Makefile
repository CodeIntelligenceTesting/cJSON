CI_OBJ = ci.o
UTILS_OBJ = ci_Utils.o
CI_LIBNAME = libcci
UTILS_LIBNAME = libcci_utils
CI_TEST = ci_test

CI_TEST_SRC = ci.c test.c

LDLIBS = -lm

LIBVERSION = 1.7.18
CI_SOVERSION = 1
UTILS_SOVERSION = 1

CI_SO_LDFLAG=-Wl,-soname=$(CI_LIBNAME).so.$(CI_SOVERSION)
UTILS_SO_LDFLAG=-Wl,-soname=$(UTILS_LIBNAME).so.$(UTILS_SOVERSION)

PREFIX ?= /usr/local
INCLUDE_PATH ?= include/cci
LIBRARY_PATH ?= lib

INSTALL_INCLUDE_PATH = $(DESTDIR)$(PREFIX)/$(INCLUDE_PATH)
INSTALL_LIBRARY_PATH = $(DESTDIR)$(PREFIX)/$(LIBRARY_PATH)

INSTALL ?= cp -a

CC = gcc -std=c89

# validate gcc version for use fstack-protector-strong
MIN_GCC_VERSION = "4.9"
GCC_VERSION := "`$(CC) -dumpversion`"
IS_GCC_ABOVE_MIN_VERSION := $(shell expr "$(GCC_VERSION)" ">=" "$(MIN_GCC_VERSION)")
ifeq "$(IS_GCC_ABOVE_MIN_VERSION)" "1"
    CFLAGS += -fstack-protector-strong
else
    CFLAGS += -fstack-protector
endif

PIC_FLAGS = -fPIC
R_CFLAGS = $(PIC_FLAGS) -pedantic -Wall -Werror -Wstrict-prototypes -Wwrite-strings -Wshadow -Winit-self -Wcast-align -Wformat=2 -Wmissing-prototypes -Wstrict-overflow=2 -Wcast-qual -Wc++-compat -Wundef -Wswitch-default -Wconversion $(CFLAGS)

uname := $(shell sh -c 'uname -s 2>/dev/null || echo false')

#library file extensions
SHARED = so
STATIC = a

## create dynamic (shared) library on Darwin (base OS for MacOSX and IOS)
ifeq (Darwin, $(uname))
	SHARED = dylib
	CI_SO_LDFLAG = ""
	UTILS_SO_LDFLAG = ""
endif

#ci library names
CI_SHARED = $(CI_LIBNAME).$(SHARED)
CI_SHARED_VERSION = $(CI_LIBNAME).$(SHARED).$(LIBVERSION)
CI_SHARED_SO = $(CI_LIBNAME).$(SHARED).$(CI_SOVERSION)
CI_STATIC = $(CI_LIBNAME).$(STATIC)

#ci_Utils library names
UTILS_SHARED = $(UTILS_LIBNAME).$(SHARED)
UTILS_SHARED_VERSION = $(UTILS_LIBNAME).$(SHARED).$(LIBVERSION)
UTILS_SHARED_SO = $(UTILS_LIBNAME).$(SHARED).$(UTILS_SOVERSION)
UTILS_STATIC = $(UTILS_LIBNAME).$(STATIC)

SHARED_CMD = $(CC) -shared -o

.PHONY: all shared static tests clean install

all: shared static tests

shared: $(CI_SHARED) $(UTILS_SHARED)

static: $(CI_STATIC) $(UTILS_STATIC)

tests: $(CI_TEST)

test: tests
	./$(CI_TEST)

.c.o:
	$(CC) -c $(R_CFLAGS) $<

#tests
#ci
$(CI_TEST): $(CI_TEST_SRC) ci.h
	$(CC) $(R_CFLAGS) $(CI_TEST_SRC)  -o $@ $(LDLIBS) -I.

#static libraries
#ci
$(CI_STATIC): $(CI_OBJ)
	$(AR) rcs $@ $<
#ci_Utils
$(UTILS_STATIC): $(UTILS_OBJ)
	$(AR) rcs $@ $<

#shared libraries .so.1.0.0
#ci
$(CI_SHARED_VERSION): $(CI_OBJ)
	$(CC) -shared -o $@ $< $(CI_SO_LDFLAG) $(LDFLAGS)
#ci_Utils
$(UTILS_SHARED_VERSION): $(UTILS_OBJ)
	$(CC) -shared -o $@ $< $(CI_OBJ) $(UTILS_SO_LDFLAG) $(LDFLAGS)

#objects
#ci
$(CI_OBJ): ci.c ci.h
#ci_Utils
$(UTILS_OBJ): ci_Utils.c ci_Utils.h ci.h


#links .so -> .so.1 -> .so.1.0.0
#ci
$(CI_SHARED_SO): $(CI_SHARED_VERSION)
	ln -s $(CI_SHARED_VERSION) $(CI_SHARED_SO)
$(CI_SHARED): $(CI_SHARED_SO)
	ln -s $(CI_SHARED_SO) $(CI_SHARED)
#ci_Utils
$(UTILS_SHARED_SO): $(UTILS_SHARED_VERSION)
	ln -s $(UTILS_SHARED_VERSION) $(UTILS_SHARED_SO)
$(UTILS_SHARED): $(UTILS_SHARED_SO)
	ln -s $(UTILS_SHARED_SO) $(UTILS_SHARED)

#install
#ci
install-cci:
	mkdir -p $(INSTALL_LIBRARY_PATH) $(INSTALL_INCLUDE_PATH)
	$(INSTALL) ci.h $(INSTALL_INCLUDE_PATH)
	$(INSTALL) $(CI_SHARED) $(CI_SHARED_SO) $(CI_SHARED_VERSION) $(INSTALL_LIBRARY_PATH)
#ci_Utils
install-utils: install-cci
	$(INSTALL) ci_Utils.h $(INSTALL_INCLUDE_PATH)
	$(INSTALL) $(UTILS_SHARED) $(UTILS_SHARED_SO) $(UTILS_SHARED_VERSION) $(INSTALL_LIBRARY_PATH)

install: install-cci install-utils

#uninstall
#ci
uninstall-cci: uninstall-utils
	$(RM) $(INSTALL_LIBRARY_PATH)/$(CI_SHARED)
	$(RM) $(INSTALL_LIBRARY_PATH)/$(CI_SHARED_VERSION)
	$(RM) $(INSTALL_LIBRARY_PATH)/$(CI_SHARED_SO)
	$(RM) $(INSTALL_INCLUDE_PATH)/ci.h
	
#ci_Utils
uninstall-utils:
	$(RM) $(INSTALL_LIBRARY_PATH)/$(UTILS_SHARED)
	$(RM) $(INSTALL_LIBRARY_PATH)/$(UTILS_SHARED_VERSION)
	$(RM) $(INSTALL_LIBRARY_PATH)/$(UTILS_SHARED_SO)
	$(RM) $(INSTALL_INCLUDE_PATH)/ci_Utils.h

remove-dir:
	$(if $(wildcard $(INSTALL_LIBRARY_PATH)/*.*),,rmdir $(INSTALL_LIBRARY_PATH))
	$(if $(wildcard $(INSTALL_INCLUDE_PATH)/*.*),,rmdir $(INSTALL_INCLUDE_PATH))

uninstall: uninstall-utils uninstall-cci remove-dir

clean:
	$(RM) $(CI_OBJ) $(UTILS_OBJ) #delete object files
	$(RM) $(CI_SHARED) $(CI_SHARED_VERSION) $(CI_SHARED_SO) $(CI_STATIC) #delete ci
	$(RM) $(UTILS_SHARED) $(UTILS_SHARED_VERSION) $(UTILS_SHARED_SO) $(UTILS_STATIC) #delete ci_Utils
	$(RM) $(CI_TEST)  #delete test
