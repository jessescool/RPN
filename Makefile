# CS15 CalcYouLater – Makefile
# Jesse Cool (jcool01)
# 3/4/23

MAKEFLAGS += -L

CXX      = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow -Iinclude
LDFLAGS  = -g3 

# Source and build directories
SRCDIR = src
BUILDDIR = build
INCDIR = include

# Object files with build directory prefix
OBJECTS = $(BUILDDIR)/main.o $(BUILDDIR)/RPNCalc.o $(BUILDDIR)/DatumStack.o $(BUILDDIR)/Datum.o $(BUILDDIR)/parser.o

RPNCalc: $(OBJECTS)
	${CXX} ${LDFLAGS} -o $@ $^

$(BUILDDIR)/main.o: $(SRCDIR)/main.cpp $(INCDIR)/RPNCalc.h $(INCDIR)/DatumStack.h $(INCDIR)/Datum.h | $(BUILDDIR)
	${CXX} ${CXXFLAGS} -c -o $@ $<

$(BUILDDIR)/RPNCalc.o: $(SRCDIR)/RPNCalc.cpp $(INCDIR)/RPNCalc.h $(INCDIR)/DatumStack.h $(INCDIR)/Datum.h | $(BUILDDIR)
	${CXX} ${CXXFLAGS} -c -o $@ $<

$(BUILDDIR)/DatumStack.o: $(SRCDIR)/DatumStack.cpp $(INCDIR)/DatumStack.h $(INCDIR)/Datum.h | $(BUILDDIR)
	${CXX} ${CXXFLAGS} -c -o $@ $<

$(BUILDDIR)/Datum.o: $(SRCDIR)/Datum.cpp $(INCDIR)/Datum.h | $(BUILDDIR)
	${CXX} ${CXXFLAGS} -c -o $@ $<

$(BUILDDIR)/parser.o: $(SRCDIR)/parser.cpp $(INCDIR)/parser.h | $(BUILDDIR)
	${CXX} ${CXXFLAGS} -c -o $@ $<

$(BUILDDIR):
	mkdir -p $(BUILDDIR)

unit_test: unit_test_driver.o $(SRCDIR)/parser.cpp $(SRCDIR)/DatumStack.cpp $(BUILDDIR)/Datum.o
	$(CXX) $^

# Usage: $ make diff_test FILE=[filename]
# Note: filename EXCLUDES file extension
diff_test:
	./theCalcYouLater < Tests/$(FILE).txt > Tests/$(FILE).gt 2>&1
	./RPNCalc < Tests/$(FILE).txt > Tests/$(FILE).out 2>&1
	diff Tests/$(FILE).gt Tests/$(FILE).out

provide:
	provide comp15 proj2_calcyoulater $(SRCDIR)/main.cpp $(INCDIR)/RPNCalc.h $(SRCDIR)/RPNCalc.cpp \
	$(INCDIR)/DatumStack.h $(SRCDIR)/DatumStack.cpp $(INCDIR)/parser.h $(SRCDIR)/parser.cpp $(INCDIR)/unit_tests.h \
	README Makefile test_programs/*.cyl Tests/*.txt

clean:
	rm -f RPNCalc $(BUILDDIR)/*.o *~

%.cylc:  %.cyl
	./cylc $^
