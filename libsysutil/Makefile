# ==================================================
# TP INF362 - libsysutil
# ==================================================

CC      = gcc
AR      = ar

CFLAGS  = -Wall -Wextra -Werror -std=c99 -g -MMD -MP
PICFLAGS= -fPIC

INCDIR  = include
SRCDIR  = src
OBJDIR  = obj
LIBDIR  = lib
TESTDIR = tests
DEMODIR = demo
BINDIR  = bin

SRC = $(wildcard $(SRCDIR)/*.c)

OBJ = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRC))
DEPS = $(OBJ:.o=.d)

LIBSTATIC  = $(LIBDIR)/libsysutil.a
LIBDYNAMIC = $(LIBDIR)/libsysutil.so

TESTS = \
	$(BINDIR)/test_strutil \
	$(BINDIR)/test_llist

DEMOS = \
	$(BINDIR)/demo \
	$(BINDIR)/demo_dl

# ==================================================

all: directories lib-static lib-dynamic $(TESTS) $(DEMOS)

# ==================================================

directories:
	mkdir -p $(OBJDIR)
	mkdir -p $(LIBDIR)
	mkdir -p $(BINDIR)

# ==================================================
# Compilation objets
# ==================================================

$(OBJDIR)/%.o: $(SRCDIR)/%.c
	$(CC) $(CFLAGS) -I$(INCDIR) -c $< -o $@

# ==================================================
# Bibliothèque statique
# ==================================================

lib-static: $(LIBSTATIC)

$(LIBSTATIC): $(OBJ)
	$(AR) rcs $@ $^

# ==================================================
# Bibliothèque dynamique
# ==================================================

lib-dynamic: $(LIBDYNAMIC)

$(LIBDYNAMIC): $(SRC)
	$(CC) $(PICFLAGS) -shared -I$(INCDIR) $^ -o $@

# ==================================================
# TESTS
# ==================================================

$(BINDIR)/test_strutil: $(TESTDIR)/test_strutil.c $(OBJ)
	$(CC) $(CFLAGS) -I$(INCDIR) $^ -o $@

$(BINDIR)/test_llist: $(TESTDIR)/test_llist.c $(OBJ)
	$(CC) $(CFLAGS) -I$(INCDIR) $^ -o $@

# ==================================================
# DEMO
# ==================================================

$(BINDIR)/demo: $(DEMODIR)/demo.c $(OBJ)
	$(CC) $(CFLAGS) -I$(INCDIR) $^ -o $@

$(BINDIR)/demo_dl: $(DEMODIR)/demo_dl.c
	$(CC) $(CFLAGS) -I$(INCDIR) $< -ldl -o $@

# ==================================================
# TEST
# ==================================================

test: $(TESTS)
	@echo ""
	@echo "Compilation des tests : OK"
	@echo ""
	@echo "./bin/test_strutil"
	@echo "./bin/test_llist"

# ==================================================
# NM
# ==================================================

nm-check: lib-static
	nm -g $(LIBSTATIC)

# ==================================================
# OBJDUMP
# ==================================================

objdump-check:
	objdump -d $(OBJDIR)/strutil.o

# ==================================================
# DEMO DL
# ==================================================

demo-dl: $(BINDIR)/demo_dl
	./$(BINDIR)/demo_dl

# ==================================================

clean:
	rm -rf $(OBJDIR)

fclean: clean
	rm -rf $(LIBDIR)
	rm -rf $(BINDIR)

re: fclean all

help:
	@echo "all             : compilation complete"
	@echo "lib-static      : cree libsysutil.a"
	@echo "lib-dynamic     : cree libsysutil.so"
	@echo "test            : compile les tests"
	@echo "demo-dl         : execute demo_dl"
	@echo "nm-check        : analyse des symboles"
	@echo "objdump-check   : desassemblage"
	@echo "clean"
	@echo "fclean"
	@echo "re"

# ==================================================

-include $(DEPS)

.PHONY: all clean fclean re help test \
	lib-static lib-dynamic \
	nm-check objdump-check demo-dl directories