# CS15 CalcYouLater – Makefile
# Jesse Cool (jcool01)
# 3/4/23

MAKEFLAGS += -L

CXX      = clang++
CXXFLAGS = -g3 -Wall -Wextra -Wpedantic -Wshadow
LDFLAGS  = -g3 

CalcYouLater: main.o RPNCalc.o DatumStack.o Datum.o parser.o
	${CXX} ${LDFLAGS} -o $@ $^

main.o: main.cpp RPNCalc.h DatumStack.h Datum.h

RPNCalc.o: RPNCalc.cpp RPNCalc.h DatumStack.h Datum.h

DatumStack.o: DatumStack.cpp DatumStack.h Datum.h

unit_test: unit_test_driver.o parser.cpp DatumStack.cpp DatumStack.cpp Datum.o
	$(CXX) $^

# Usage: $ make diff_test FILE=[filename]
# Note: filename EXCLUDES file extension
diff_test:
	./theCalcYouLater < $(FILE).txt > $(FILE).gt 2>&1
	./CalcYouLater < $(FILE).txt > $(FILE).out 2>&1
	diff $(FILE).gt $(FILE).out

parser.o: parser.cpp parser.h

provide:
	provide comp15 proj2_calcyoulater main.cpp RPNCalc.h RPNCalc.cpp \
	DatumStack.h DatumStack.cpp parser.h parser.cpp unit_tests.h \
	README Makefile *.cyl *.txt

clean:
	rm -f a.out *~

%.cylc:  %.cyl
	./cylc $^
