GSL_PATH ?= /net/ens/renault/save/gsl-2.6/install

CFLAGS = -std=c99 -Wall -Wextra -fPIC -g3 $(shell pkg-config --cflags gsl) -I$(GSL_PATH)/include
LDFLAGS = -lm -lgsl -lgslcblas -ldl $(shell pkg-config --libs gsl) \
	-L$(GSL_PATH)/lib -L$(GSL_PATH)/lib64 \
	-Wl,--rpath=${GSL_PATH}/lib

all: build install exec

build: server client

server: src/server.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -I src -o server src/server.c ${LDFLAGS}

player_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -I src -c $< -o player_fpic.o

client: player_fpic.o
	gcc ${LDFLAGS} -I. -shared player_fpic.o -o libclient.so

exec:
	./install/server install/libclient.so install/libclient.so

alltests:

test: alltests

install: server libclient.so test
	mkdir -p install
	mv server install/
	mv libclient.so install/


clean:
	@rm -f *~ src/*~ test/*~
	@rm -f install/*

.PHONY: client install test clean
