# 1. Extensions
SUFFIXES = .pgc .c

# 2. Executable name
bin_PROGRAMS = sample5

# 3. Maping original fonts
sample5_SOURCES = \
    src/sample5.pgc

sample5_CPPFLAGS = $(PG_INCLUDES)
sample5_LDFLAGS  = $(PG_LDFLAGS)
sample5_LDADD    = -lecpg

# 4. Integigent sulfix rules for the subdirectories
# O @mkdir -p $(@D) make sure that directory  build/src/ will be created before ecpg runs
.pgc.c:
	@mkdir -p $(@D)
	$(ECPG) $(PG_INCLUDES) -o $@ $<

# 5. Automatic cleaning
CLEANFILES = $(filter %.c, $(sample5_SOURCES:.pgc=.c))

