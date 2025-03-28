all: build install

build: server client

# Assurez-vous que graph.h est inclus avant de compiler server.c
server: src/server.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -o server src/server.c ${LDFLAGS}

player_fpic.o: src/player.c src/player.h src/move.h src/graph.h
	gcc ${CFLAGS} -I src -c $< -o player_fpic.o

client: player_fpic.o
	gcc ${LDFLAGS} -I. -shared player_fpic.o -o libclient.so

exec:
	./install/server install/libclient.so install/libclient.so

alltests:

test: alltests

install: server client test
	mkdir -p install
	mv server install/
	mv libclient.so install/

clean:
	@rm -f *~ src/*~ test/*~ player_fpic.o
	@rm -f install/* server libclient.so

.PHONY: all build client install test clean alltests