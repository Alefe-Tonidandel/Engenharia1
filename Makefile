FLAGS = -std=c++17 -Wall -Wextra -Isrc
PICFLAGS = $(FLAGS) -fPIC
LDFLAGS = -Lbin -ldataAccess -llogicaNegocio -Wl,-rpath,bin

# camada de logica de negocio: entidades, tipos de valor e servicos (regras)
LOGICA_SRC = src/data.cpp src/dinheiro.cpp src/item_estoque.cpp \
             src/produto_impl.cpp src/lote_impl.cpp src/venda_impl.cpp \
             src/usuario_impl.cpp src/sessao_impl.cpp \
             src/servico_cadastros_impl.cpp src/servico_estoque.cpp
# camada de acesso a dados: o repositorio (so conhece a interface Banco)
DADOS_SRC = src/banco_impl.cpp
# app: a fabrica (monta os objetos das duas camadas) fica no executavel
APP_SRC = src/main.cpp src/fabrica_impl.cpp

LOGICA_OBJ = $(patsubst src/%.cpp,bin/%.pic.o,$(LOGICA_SRC))
DADOS_OBJ = $(patsubst src/%.cpp,bin/%.pic.o,$(DADOS_SRC))

LIB_LOGICA = bin/liblogicaNegocio.so
LIB_DADOS = bin/libdataAccess.so
LIBS = $(LIB_LOGICA) $(LIB_DADOS)

all: $(LIBS) bin/app bin/unit_testes bin/func_testes

bin/%.pic.o: src/%.cpp
	mkdir -p bin
	g++ $(PICFLAGS) -c $< -o $@

# a logica nao depende de nenhuma outra biblioteca
$(LIB_LOGICA): $(LOGICA_OBJ)
	mkdir -p bin
	g++ -shared -o $@ $^

# o acesso a dados depende da logica (usa as entidades)
$(LIB_DADOS): $(DADOS_OBJ) $(LIB_LOGICA)
	mkdir -p bin
	g++ -shared -o $@ $(DADOS_OBJ) -Lbin -llogicaNegocio -Wl,-rpath,bin

build: $(LIBS)
	mkdir -p bin
	g++ $(FLAGS) $(APP_SRC) $(LDFLAGS) -o bin/app

run: build
	./bin/app

build_unit: $(LIBS)
	mkdir -p bin
	g++ $(FLAGS) test/unit/*.cpp src/fabrica_impl.cpp $(LDFLAGS) -o bin/unit_testes

run_unit: build_unit
	./bin/unit_testes

build_func: $(LIBS)
	mkdir -p bin
	g++ $(FLAGS) test/funcional/*.cpp $(LDFLAGS) -o bin/func_testes

run_func: build_func
	./bin/func_testes

test: run_unit run_func

docs:
	doxygen Doxyfile
	-explorer.exe "$$(wslpath -w docs/html/index.html)"

clean:
	rm -f bin/app bin/unit_testes bin/func_testes bin/*.so bin/*.pic.o

.PHONY: all build run build_unit run_unit build_func run_func test docs clean
