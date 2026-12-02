LOCATION=/usr/local
HEADS=$(shell find /usr/include -type f -name *.h)
CFLAGS=-Wall -O2 `pkg-config --libs --cflags glib-2.0 gio-2.0` `pkg-config --libs gattlib`
LIBS=-lgattlib `pkg-config --libs gio-2.0` -lglib-2.0 -lm

OBJ=owonb35
OFILES=
default: owonb35

.c.o:
	${CC} ${CFLAGS} $(COMPONENTS) -c $*.c

all: ${OBJ}

owonb35: ${OFILES} owonb35.c
	${CC} ${CFLAGS} $(COMPONENTS) owonb35.c ${OFILES} -o owonb35 ${LIBS}

owonb35-coverage: ${OFILES} owonb35.c
	${CC} ${CFLAGS} --coverage $(COMPONENTS) owonb35.c ${OFILES} -o owonb35 ${LIBS}

install: ${OBJ}
	cp owonb35 ${LOCATION}/bin/

clean:
	rm -f *.o *core ${OBJ}
	rm -f test/test_measurements

.PHONY: test
test: owonb35-coverage test/test_measurements
	./test/test_measurements
	sh test/test_cli.sh ./owonb35

test/test_measurements: test/test_measurements.c owonb35.c
	${CC} ${CFLAGS} $(COMPONENTS) -UNDEBUG test/test_measurements.c -o test/test_measurements ${LIBS}
