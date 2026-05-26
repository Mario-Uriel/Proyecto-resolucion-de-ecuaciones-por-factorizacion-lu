# Compilador y banderas.
CXX := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2

# Ejecutables del proyecto:
# - lu_solver.exe: resuelve Ax=b con LU.
# - descompocicon.exe: muestra la descomposicion LU.
# - substitute.exe: aplica el pseudocodigo de sustitucion sobre matriz LU compacta.
# - ludecomp.exe: ejecuta Ludecomp completo (Decompose + Substitute con tol).
# - prototipo-1.exe: demostracion paso a paso con ejemplos guiados.
# - prototipo-2.exe: demostracion paso a paso con sistema ingresado por usuario.
# - prototipo-3.exe: demostracion paso a paso con interfaz simple y salida organizada.
# - prototipo-4.exe: igual a prototipo-3 pero permite ejecutar varias operaciones seguidas.
TARGET_MAIN := bin/lu_solver.exe
TARGET_DESCOMP := bin/descompocicon.exe
TARGET_SUBSTITUTE := bin/substitute.exe
TARGET_LUDECOMP := bin/ludecomp.exe
TARGET_PROTO1 := bin/prototipo-1.exe
TARGET_PROTO2 := bin/prototipo-2.exe
TARGET_PROTO3 := bin/prototipo-3.exe
TARGET_PROTO4 := bin/prototipo-4.exe

# Fuentes de cada ejecutable.
SRC_MAIN := src/main.cpp
SRC_DESCOMP := src/descompocicon.cpp
SRC_SUBSTITUTE := src/substitute.cpp
SRC_LUDECOMP := src/ludecomp.cpp
SRC_PROTO1 := src/prototipo-1.cpp
SRC_PROTO2 := src/prototipo-2.cpp
SRC_PROTO3 := src/prototipo-3.cpp
SRC_PROTO4 := src/prototipo-4.cpp

.PHONY: all run run_descompocicon run_substitute run_ludecomp run_prototipo1 run_prototipo2 run_prototipo3 run_prototipo4 clean

# Uso:
# - make                  -> compila todos los programas
# - make run              -> ejecuta el solver principal
# - make run_descompocicon -> ejecuta el programa de descomposicion
# - make run_substitute   -> ejecuta el programa de sustitucion
# - make run_ludecomp     -> ejecuta Ludecomp completo con tolerancia
# - make run_prototipo1   -> ejecuta demostracion paso a paso con ejemplos
# - make run_prototipo2   -> ejecuta demostracion paso a paso con sistema del usuario
# - make run_prototipo3   -> ejecuta demostracion paso a paso con salida organizada
# - make run_prototipo4   -> ejecuta demostracion organizada y permite repetir operaciones
# - make clean            -> elimina binarios generados
all: $(TARGET_MAIN) $(TARGET_DESCOMP) $(TARGET_SUBSTITUTE) $(TARGET_LUDECOMP) $(TARGET_PROTO1) $(TARGET_PROTO2) $(TARGET_PROTO3) $(TARGET_PROTO4)

$(TARGET_MAIN): $(SRC_MAIN)
	$(CXX) $(CXXFLAGS) $(SRC_MAIN) -o $(TARGET_MAIN)

$(TARGET_DESCOMP): $(SRC_DESCOMP)
	$(CXX) $(CXXFLAGS) $(SRC_DESCOMP) -o $(TARGET_DESCOMP)

$(TARGET_SUBSTITUTE): $(SRC_SUBSTITUTE)
	$(CXX) $(CXXFLAGS) $(SRC_SUBSTITUTE) -o $(TARGET_SUBSTITUTE)

$(TARGET_LUDECOMP): $(SRC_LUDECOMP)
	$(CXX) $(CXXFLAGS) $(SRC_LUDECOMP) -o $(TARGET_LUDECOMP)

$(TARGET_PROTO1): $(SRC_PROTO1)
	$(CXX) $(CXXFLAGS) $(SRC_PROTO1) -o $(TARGET_PROTO1)

$(TARGET_PROTO2): $(SRC_PROTO2)
	$(CXX) $(CXXFLAGS) $(SRC_PROTO2) -o $(TARGET_PROTO2)

$(TARGET_PROTO3): $(SRC_PROTO3)
	$(CXX) $(CXXFLAGS) $(SRC_PROTO3) -o $(TARGET_PROTO3)

$(TARGET_PROTO4): $(SRC_PROTO4)
	$(CXX) $(CXXFLAGS) $(SRC_PROTO4) -o $(TARGET_PROTO4)

run: $(TARGET_MAIN)
	./$(TARGET_MAIN)

run_descompocicon: $(TARGET_DESCOMP)
	./$(TARGET_DESCOMP)

run_substitute: $(TARGET_SUBSTITUTE)
	./$(TARGET_SUBSTITUTE)

run_ludecomp: $(TARGET_LUDECOMP)
	./$(TARGET_LUDECOMP)

run_prototipo1: $(TARGET_PROTO1)
	./$(TARGET_PROTO1)

run_prototipo2: $(TARGET_PROTO2)
	./$(TARGET_PROTO2)

run_prototipo3: $(TARGET_PROTO3)
	./$(TARGET_PROTO3)

run_prototipo4: $(TARGET_PROTO4)
	./$(TARGET_PROTO4)

clean:
	rm -f $(TARGET_MAIN) $(TARGET_DESCOMP) $(TARGET_SUBSTITUTE) $(TARGET_LUDECOMP) $(TARGET_PROTO1) $(TARGET_PROTO2) $(TARGET_PROTO3) $(TARGET_PROTO4)
