GSL_PATH ?= /net/ens/renault/save/gsl-2.6/install

CFLAGS = -std=c99 -Wall -Wextra -fPIC -g3 -I$(GSL_PATH)/include
LDFLAGS = -lm -lgsl -lgslcblas -ldl \
	-L$(GSL_PATH)/lib -L$(GSL_PATH)/lib64 \
	-Wl,--rpath=${GSL_PATH}/lib
COVERAGE_FLAGS = --coverage -fprofile-abs-path

all: build build_tests install

build: graph server client client2
	@echo "Building all components..."

server: src/server.c gen_graph.o src/player.h src/move.h
	@echo "Compiling server..."
	@gcc $(CFLAGS) $< gen_graph.o -o $@ $(LDFLAGS)

player.o: src/player.c src/our_player.h src/move.h src/graph.h
	@gcc $(CFLAGS) -c $< -o $@

player_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	@gcc $(CFLAGS) -I src -c $< -o $@

player2_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	@gcc $(CFLAGS) -I src -c $< -o $@	

gen_graph.o: src/gen_graph.c src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) -c $< -o $@

gen_graph_cov.o: src/gen_graph.c src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

player_cov.o: src/player.c src/our_player.h src/move.h src/graph.h
	@gcc $(CFLAGS) $(COVERAGE_FLAGS) -c $< -o $@

test_graph.o: test/test_graph.c src/gen_graph.h
	@gcc $(CFLAGS) -c $< -o $@

test_player.o: test/test_player.c src/our_player.h src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) -c $< -o $@

test_main.o: test/test_main.c
	@gcc $(CFLAGS) -c $< -o $@

client: player_fpic.o gen_graph.o
	@echo "Compiling client..."
	@gcc -I. -shared player_fpic.o gen_graph.o -o libclient.so $(LDFLAGS)

client2: player2_fpic.o gen_graph.o
	@echo "Compiling client2..."
	@gcc -I. -shared player2_fpic.o gen_graph.o -o libclient2.so $(LDFLAGS)

graph: src/gen_graph.c src/gen_graph.h src/graph.h
	@gcc $(CFLAGS) -DEXE -I src $< -o $@ $(LDFLAGS)

exec:
	@echo "Executing server..."
	@./install/server install/libclient.so install/libclient2.so

build_tests: test_main.o test_graph.o test_player.o gen_graph_cov.o player_cov.o
	@echo "Compiling tests..."
	@gcc $^ $(COVERAGE_FLAGS) -lgcov -o alltests $(LDFLAGS)
	@rm -f *.o

alltest_is_install := $(shell find ./install -name "alltests")

test: build_tests
	@echo "Executing alltests"
	@if [ -z "$(strip $(alltest_is_install))" ]; then \
		./alltests; \
	else \
		./install/alltests; \
	fi

install: server client client2 build_tests
	@echo "Installing..."
	@mv server *.so alltests graph install

coverage: build_tests
	@echo "==> Exécution des tests"
	@./alltests
	@echo "==> Génération des rapports de couverture"
	@gcov gen_graph_cov.o player_cov.o > /dev/null
	@echo "==> Lignes non testées dans gen_graph.c :"
	@grep "#####" src/gen_graph.c.gcov || echo "Aucune ligne non testée"
	@echo "==> Lignes non testées dans player.c :"
	@grep "#####" src/player.c.gcov || echo "Aucune ligne non testée"

clean:
	@echo "Cleaning up..."
	@rm -f *~ src/*~ test/*~ 
	@rm -f *.o install/* alltests *.so server graph *.png *.dot
	@find . \( -name "*.gcno" -o -name "*.gcda" -o -name "*.gcov" -o -name "*.gch" \) -exec rm -f {} \;

clang:
	@find . -name "*.[ch]" | xargs clang-format -i


.PHONY: all build server client client2 install test clean graph exec build_tests coverage clang

#clear ; make clean ; make ;./install/server -m 3 -M 100 install/libclient.so install/libclient2.so
