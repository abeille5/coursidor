GSL_PATH ?= /net/ens/renault/save/gsl-2.6/install

CFLAGS = -std=c99 -Wall -Wextra -fPIC -g3 $(shell pkg-config --cflags gsl) -I$(GSL_PATH)/include
LDFLAGS = -lm -lgsl -lgslcblas -ldl $(shell pkg-config --libs gsl) \
	-L$(GSL_PATH)/lib -L$(GSL_PATH)/lib64 \
	-Wl,--rpath=${GSL_PATH}/lib

all: build install exec

build: server client

# Assurez-vous que graph.h est inclus avant de compiler server.c
server: src/server.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -o server src/server.c ${LDFLAGS}

player2.o: src/player.c src/player2.h src/move.h src/graph.h
	gcc ${CFLAGS} -c $< -o player2.o

player_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -I src -c $< -o player_fpic.o

test_player.o: test/test_player.c src/player2.h
	gcc ${CFLAGS} -c $< -o test_player.o

libclient.so: player_fpic.o
		gcc ${LDFLAGS} -I. -shared player_fpic.o -o libclient.so

client: player_fpic.o
	gcc ${LDFLAGS} -I. -shared player_fpic.o -o libclient.so

exec:
	./install/server install/libclient.so install/libclient.so

alltests: test_player.o player2.o
	gcc $^ ${LDFLAGS} -o test_player
	@echo RUNNING TESTS
	./test_player
	@echo TESTS PASSED

test: alltests

install: server client test
	mkdir -p install
	mv server install/
	mv libclient.so install/

clean:
	@rm -f *~ src/*~ test/*~ player_fpic.o test_player test_player.o player2.o player.o
	@rm -f install/* server libclient.so

.PHONY: all build client install test clean alltests
