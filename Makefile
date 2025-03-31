GSL_PATH ?= /net/ens/renault/save/gsl-2.6/install

CFLAGS = -std=c99 -Wall -Wextra -fPIC -g3 -I$(GSL_PATH)/include
LDFLAGS = -lm -lgsl -lgslcblas -ldl \
	-L$(GSL_PATH)/lib -L$(GSL_PATH)/lib64 \
	-Wl,--rpath=${GSL_PATH}/lib

all: build install exec

build: server client graph
	@echo "Building all components..."

server: src/server.c src/player.h src/move.h src/graph.h
	@echo "Compiling server..."
	@gcc $(CFLAGS) $< -o $@ $(LDFLAGS)

player2.o: src/player.c src/player2.h src/move.h src/graph.h
	@gcc $(CFLAGS) -c $< -o $@

player_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	@gcc $(CFLAGS) -I src -c $< -o $@

gen_graph.o: src/gen_graph.c src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) -c $< -o $@

test_graph.o: test/test_graph.c src/gen_graph.h
	@gcc $(CFLAGS) -c $< -o $@

test_player.o: test/test_player.c src/player2.h
	@gcc $(CFLAGS) -c $< -o $@

test_main.o: test/test_main.c
	@gcc $(CFLAGS) -c $< -o $@

client: player_fpic.o

	@gcc -I. -shared player_fpic.o -o libclient.so $(LDFLAGS)

graph: src/gen_graph.c src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) -DEXE -I src $< -o $@ $(LDFLAGS)

exec:
	@echo "Executing server..."
	@./install/server install/libclient.so install/libclient.so

alltests: test_main.o test_graph.o test_player.o gen_graph.o player2.o
	@echo "Compiling tests..."
	@gcc $^ -lgcov -o alltests* $(LDFLAGS)

test: alltests

install: server client test
	@echo "Installing..."
	@mkdir -p install/tests
	@mv server *.so alltests* install
	@mv test_* install/tests

clean:
	@echo "Cleaning up..."
	@rm -f *~ src/*~ test/*~ 
	@rm -f *.o install/*/* alltests* *.so server graph
	@rm -rf install/*

.PHONY: all build server client install test clean graph exec alltests
