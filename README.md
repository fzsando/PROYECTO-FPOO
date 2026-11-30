# Proyecto FPOO - Simulador de Parqueo y Abordaje (Entrega 1)

abstraccion del juego en c++ con interfaz por consola. el sistema lee niveles desde un archivo de texto, instancia los objetos dinamicamente y el usuario ve el estado del tablero impreso en la terminal.

## Documentacion

| Archivo | Que es |
|---|---|
| `requerimientos.md` | historias de usuario y criterios de aceptacion |
| `diagrama_clases.puml` | diagrama de clases uml |
| `crc.md` | documentacion crc (clases, responsabilidades y colaboradores) |

## Estado del Proyecto y Aclaracion a Evaluadores

el proyecto se encuentra en transicion hacia la entrega 2. por esta razon, el repositorio ya contiene archivos e integraciones iniciales de la libreria grafica sfml agregadas por mike. 

importante: para calificar la entrega 1 (version de consola), por favor no compilen los archivos graficos ni sfml, ya que generaran conflicto de doble main. sigan unicamente las instrucciones de compilacion descritas abajo.

## Equipo y Clases

* Paula (Integrante 1 - Requerimientos y diseno):
  * **Documentacion:** redaccion de historias de usuario, diagramas uml y tarjetas crc.
* Jessica (Integrante 2 - Vehiculos y tablero):
  * **Vehiculo:** clase base con atributos de orientacion, color y posicion.
  * **Carro / Bus:** clases derivadas de vehiculo.
  * **Tablero:** matriz que gestiona el espacio y las coordenadas.
* Miguel (Integrante 3 - Pasajeros y parqueo):
  * **Pasajero:** gestiona los grupos por color.
  * **FilaEstatica / FilaRotatoria:** colas de abastecimiento y espera para el abordaje.
  * **ZonaParqueo:** gestiona los 4 espacios de estacionamiento final.
* Andres (Integrante 4 - Controlador, carga y prototipo):
  * **CargadorNivel:** lee los .txt e instancia el tablero y vehiculos con `new`.
  * **Vista:** imprime el tablero en ascii y pide la entrada del usuario.
  * **Controlador:** coordina las clases, interpreta los comandos y maneja el ciclo de juego.
* Mike (Integracion Grafica):
  * **Motor visual:** en esta etapa preparo el entorno visual (sfml) y la estructura de carpetas para que la logica de consola pueda migrar en la entrega 2.

## Codigo y Compilacion

para compilar correctamente la version de consola aislando la interfaz grafica, ejecute:

```bash
g++ main.cpp modelo/*.cpp vista/*.cpp controlador/*.cpp -o juego

para ejecutar el programa, asegurese de tener el archivo nivel1.txt en la misma ruta y corra:

windows: .\juego.exe

linux/mac: ./juego

-  Pendientes de diseño

[ ] agregar el atributo id a los vehiculos para seleccionarlos desde la consola.

[ ] conectar el controlador con la logica de movimiento en la matriz del tablero.

[ ] implementar el chequeo de victoria (parqueo lleno) o derrota.

[ ] migrar la vista de consola a los graficos sfml de mike.

## Pruebas unitarias

Las pruebas usan `assert` y no necesitan librerias externas. Desde la raiz del repositorio:

```bash
make -C tests test
```

Compila y corre `test_pasajeros_filas`, `test_parqueo_vehiculos`, `test_abordaje` y `test_vista_filas_zonas`. Tambien se pueden borrar los ejecutables con `make -C tests clean`.

## Documentacion de pasajeros, parqueo y abordaje

| Archivo | Que es |
|---|---|
| `documentacion/documentacion_crc.md` | fichas CRC (incluye `GestorParqueo` y `CicloAbordaje`) |
| `documentacion/diagrama_clases_pasajeros_parqueo.puml` | subdiagrama UML de esta parte, version actual del codigo |
| `documentacion/informe_poo_solid_pasajeros_parqueo.md` | informe de POO y SOLID de esta parte |
