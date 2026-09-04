GARFIELD_HOME ?= /home/leostocco/garfieldpp
GARFIELD_PREFIX ?= $(GARFIELD_HOME)/install
INCDIR = $(GARFIELD_PREFIX)/include
LIBDIR = $(GARFIELD_PREFIX)/lib

# Compiler flags
CFLAGS = -Wall -Wextra -Wno-long-long \
	`root-config --cflags` \
	-O3 -fno-common -c \
	-I$(INCDIR) -I$(INCDIR)/Garfield

# Debug flags
# CFLAGS += -g

LDFLAGS = -L$(LIBDIR) -Wl,-rpath,$(LIBDIR) -lGarfield -lMagboltz -lHeed -lDegrade
LDFLAGS += `root-config --glibs` -lGeom -lgfortran -lm
# LDFLAGS += -g

gem: gem.C 
	$(CXX) $(CFLAGS) gem.C
	$(CXX) `root-config --cflags` -o gem gem.o $(LDFLAGS)
	rm gem.o

run: gem
	LD_LIBRARY_PATH=$(LIBDIR):$(shell root-config --libdir):$$LD_LIBRARY_PATH ./gem

clean:
	rm -f gem gem.o
