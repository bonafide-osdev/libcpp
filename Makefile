C_CODE = support.c
CPP_CODE = iostream.cpp newanddelete.cpp
ASM_CODE = startcpp.s
CLEAN = libc++.a

all: $(OBJECTS) libc++.a

CFLAGS += -I$(STAGING)/include
CXXFLAGS += -I$(STAGING)/include/c++ -I$(STAGING)/include

LIB_NAME = libc++

INSTALL_LIBS = libc++.a startcpp.o

# The template C++ programs include, a wrapper around lib's
install-dev-extras:
	@mkdir -p $(DESTDIR)/build/
	@cp Makefile.user $(DESTDIR)/build/Makefile.user-c++

install-dev: install-dev-extras

include $(BUILD_HELPERS)/Makefile.common
