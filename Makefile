C_CODE = support.c
CPP_CODE = iostream.cpp newanddelete.cpp
ASM_CODE = startcpp.s
CLEAN = libc++.a

all: $(OBJECTS) libc++.a

CFLAGS += -I$(STAGING)/include
CXXFLAGS += -I$(STAGING)/include/c++

LIB_NAME = libc++

INSTALL_LIBS = libc++.a startcpp.o

# The template and linker script C++ programs build with
install-dev-extras:
	@mkdir -p $(DESTDIR)/build/
	@cp Makefile.user $(DESTDIR)/build/Makefile.user-c++
	@cp link.ld $(DESTDIR)/build/user-c++-link.ld

install-dev: install-dev-extras

include $(BUILD_HELPERS)/Makefile.common
