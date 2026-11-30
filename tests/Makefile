# Pruebas unitarias (assert). Se ejecutan desde la raiz del repositorio:
#   make -C tests test      -> compila y corre todas las pruebas
#   make -C tests clean     -> borra lo compilado
# No usar -DNDEBUG: se desactivarian los assert.

CXX      ?= g++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -g
RAIZ      = ..
MODELO    = $(filter-out $(RAIZ)/modelo/Vvehiculos.cpp,$(wildcard $(RAIZ)/modelo/*.cpp)) $(RAIZ)/modelo/Vvehiculos.cpp
PRUEBAS   = test_pasajeros_filas test_parqueo_vehiculos test_abordaje test_vista_filas_zonas

.PHONY: test clean
test: $(PRUEBAS)
	@for t in $(PRUEBAS); do cd $(RAIZ) && ./tests/$$t || exit 1; cd tests; done
	@echo "TODAS LAS PRUEBAS PASARON"

test_pasajeros_filas: test_pasajeros_filas.cpp $(MODELO)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_parqueo_vehiculos: test_parqueo_vehiculos.cpp $(MODELO)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_abordaje: test_abordaje.cpp $(RAIZ)/controlador/CicloAbordaje.cpp $(RAIZ)/controlador/CargadorNivel.cpp $(MODELO)
	$(CXX) $(CXXFLAGS) $^ -o $@

test_vista_filas_zonas: test_vista_filas_zonas.cpp $(RAIZ)/vista/Vista.cpp $(MODELO)
	$(CXX) $(CXXFLAGS) $^ -o $@

clean:
	rm -f $(PRUEBAS)
