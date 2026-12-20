# CTK Coreutils Makefile

# Load config
ifeq ($(wildcard .config),.config)
    $(shell sed 's/^CONFIG_//' .config > .config.tmp)
    -include .config.tmp
    $(shell rm -f .config.tmp)
else
    -include .config
endif

BUILD_DIR ?= build
PREFIX ?= /usr/local
ENABLE_COLOR ?= y
OPTIMIZATION_LEVEL ?= 2
DEBUG_MODE ?= n
STATIC_BUILD ?= n
SINGLE_BINARY ?= n

CC ?= gcc
CFLAGS = -Wall -Wextra -pedantic
CFLAGS += -O$(OPTIMIZATION_LEVEL)
CFLAGS += -Iinclude

ifeq ($(DEBUG_MODE),y)
    CFLAGS += -g -DDEBUG
endif

ifeq ($(STATIC_BUILD),y)
    LDFLAGS += -static
endif

ifeq ($(ENABLE_COLOR),y)
    CFLAGS += -DCTK_ENABLE_COLOR
endif

ifeq ($(SINGLE_BINARY),y)
    CFLAGS += -DCTK_SINGLE_BINARY
endif

# Sysdeps support
SYSDEPS_DIR ?= sysdeps/posix-generic
ifdef SYSDEPS_DIR
    CFLAGS += -I$(SYSDEPS_DIR)
endif

LIB_SRCS = lib/ctk.c lib/args.c lib/color.c lib/format.c
LIB_OBJS = $(LIB_SRCS:.c=.o)

SYSDEPS_SRCS = $(wildcard $(SYSDEPS_DIR)/*.c)
SYSDEPS_OBJS = $(SYSDEPS_SRCS:.c=.o)

UTIL_SRCS =

ifeq ($(wildcard .config),)
    UTIL_SRCS = src/ls.c src/cat.c src/cp.c src/mv.c src/rm.c src/mkdir.c src/echo.c src/pwd.c
else
    ifeq ($(UTIL_LS),y)
        UTIL_SRCS += src/ls.c
    endif
    ifeq ($(UTIL_CAT),y)
        UTIL_SRCS += src/cat.c
    endif
    ifeq ($(UTIL_CP),y)
        UTIL_SRCS += src/cp.c
    endif
    ifeq ($(UTIL_MV),y)
        UTIL_SRCS += src/mv.c
    endif
    ifeq ($(UTIL_RM),y)
        UTIL_SRCS += src/rm.c
    endif
    ifeq ($(UTIL_MKDIR),y)
        UTIL_SRCS += src/mkdir.c
    endif
    ifeq ($(UTIL_ECHO),y)
        UTIL_SRCS += src/echo.c
    endif
    ifeq ($(UTIL_PWD),y)
        UTIL_SRCS += src/pwd.c
    endif
    ifeq ($(UTIL_CHMOD),y)
        UTIL_SRCS += src/chmod.c
    endif
    ifeq ($(UTIL_LN),y)
        UTIL_SRCS += src/ln.c
    endif
    ifeq ($(UTIL_HEAD),y)
        UTIL_SRCS += src/head.c
    endif
    ifeq ($(UTIL_TAIL),y)
        UTIL_SRCS += src/tail.c
    endif
    ifeq ($(UTIL_WC),y)
        UTIL_SRCS += src/wc.c
    endif
    ifeq ($(UTIL_SORT),y)
        UTIL_SRCS += src/sort.c
    endif
    ifeq ($(UTIL_UNIQ),y)
        UTIL_SRCS += src/uniq.c
    endif
    ifeq ($(UTIL_GREP),y)
        UTIL_SRCS += src/grep.c
    endif
endif

.PHONY: all clean install defconfig config menuconfig tkconfig help autoconf

all: autoconf $(BUILD_DIR) $(LIB_OBJS) $(SYSDEPS_OBJS)
ifeq ($(SINGLE_BINARY),y)
	@echo "Building single binary 'ctkbox'..."
	$(CC) $(CFLAGS) $(LIB_OBJS) $(SYSDEPS_OBJS) $(UTIL_SRCS) src/main.c $(LDFLAGS) -o $(BUILD_DIR)/ctkbox
else
	@echo "Building individual utilities..."
	for src in $(UTIL_SRCS); do \
		base=$$(basename $$src .c); \
		$(CC) $(CFLAGS) $$src $(LIB_OBJS) $(SYSDEPS_OBJS) $(LDFLAGS) -o $(BUILD_DIR)/$$base; \
	done
endif

# Generate autoconf.h based on .config
autoconf:
	@echo "/* Auto-generated configuration */" > include/autoconf.h
	@echo "#ifndef AUTOCONF_H" >> include/autoconf.h
	@echo "#define AUTOCONF_H" >> include/autoconf.h
	@if [ -f .config ]; then \
		grep '=y' .config | sed 's/=y$$//' | sed 's/^/#define /' >> include/autoconf.h; \
	fi
	@echo "#endif /* AUTOCONF_H */" >> include/autoconf.h

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

install: all
	mkdir -p $(DESTDIR)$(PREFIX)/bin
ifeq ($(SINGLE_BINARY),y)
	install -m 755 $(BUILD_DIR)/ctkbox $(DESTDIR)$(PREFIX)/bin/ctkbox
	@echo "Creating symlinks..."
	for src in $(UTIL_SRCS); do \
		base=$$(basename $$src .c); \
		ln -sf ctkbox $(DESTDIR)$(PREFIX)/bin/$$base; \
	done
else
	for src in $(UTIL_SRCS); do \
		base=$$(basename $$src .c); \
		install -m 755 $(BUILD_DIR)/$$base $(DESTDIR)$(PREFIX)/bin/$$base; \
	done
endif

clean:
	rm -rf $(BUILD_DIR) *.o lib/*.o .config.tmp include/autoconf.h

defconfig:
	cp configs/defconfig .config
	@echo "Default configuration created (.config)"

menuconfig:
	@which kconfig-mconf > /dev/null 2>&1 || { echo "kconfig-mconf not found"; exit 1; }
	kconfig-mconf Kconfig

tkconfig:
	python3 config.py

help:
	@echo "Targets: all, install, clean, defconfig, menuconfig, tkconfig"
