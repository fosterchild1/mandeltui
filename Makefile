CXX := g++
SRCDIR := src
BUILDDIR := build
BINDIR := bin
SRCEXT := cpp

CXXFLAGS := -std=c++20 -Wall -Wextra -Wshadow -Werror -Wpedantic -Og
LDFLAGS := -fsanitize=address,undefined
INSTALLFLAGS := -std=c++20 -O3 -flto -ffast-math -march=native
INC := -Iinclude

TARGET := $(BINDIR)/mandelbrot

SOURCES := $(wildcard $(SRCDIR)/*.$(SRCEXT)) $(wildcard $(SRCDIR)/**/*.$(SRCEXT))
OBJECTS := $(patsubst $(SRCDIR)/%.$(SRCEXT),$(BUILDDIR)/%.o,$(SOURCES))

all: $(TARGET)

$(TARGET): $(OBJECTS) | $(BINDIR)
	$(CXX) $(LDFLAGS) $(OBJECTS) -o $@ -lncurses -lm -lgmpxx -lgmp

$(BUILDDIR)/%.o: $(SRCDIR)/%.$(SRCEXT) | $(BUILDDIR)
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $(INC) -c $< -o $@

$(BUILDDIR):
	@mkdir -p $(BUILDDIR)

$(BINDIR):
	@mkdir -p $(BINDIR)

clean:
	rm -rf $(BUILDDIR) $(BINDIR)

install: CXXFLAGS := $(INSTALLFLAGS)
install: LDFLAGS :=
install: $(TARGET)

.PHONY: all clean install
