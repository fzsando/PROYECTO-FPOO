# Bus Fever Party - Proyecto FPOO

videojuego de logica, parqueo y abordaje desarrollado en c++17 para el curso de fundamentos de programacion orientada a objetos (fpoo) de la universidad del valle. el sistema carga niveles desde archivos de texto, instancia dinamicamente los vehiculos, pasajeros y zonas del tablero aplicando principios solid y polimorfismo, y renderiza la partida en tiempo real mediante sfml 3.

## Estado del Proyecto

el proyecto cuenta con la integracion completa de la interfaz grafica en sfml 3 (entrega 2), conectando la logica del tablero, el movimiento de vehiculos, el ciclo de abordaje de pasajeros y la deteccion de victoria (parqueo completo) o derrota por bloqueo a traves de la interfaz `IVista`.

## Equipo y Clases

- Paula (Integrante 1 - Requerimientos y diseno):
  - **Documentacion:** redaccion de historias de usuario, diagramas uml y tarjetas crc.
- Jessica (Integrante 2 - Vehiculos y tablero):
  - **Vehiculo:** clase base con atributos de orientacion, color, identificador y posicion.
  - **Carro / Bus:** clases derivadas de vehiculo con diferentes capacidades y dimensiones.
  - **Tablero:** matriz que gestiona el espacio, las colisiones y las coordenadas de desplazamiento.
- Miguel (Integrante 3 - Pasajeros y parqueo):
  - **Pasajero:** gestiona los grupos por color.
  - **FilaEstatica / FilaRotatoria:** colas de abastecimiento y espera para el abordaje.
  - **ZonaParqueo / GestorParqueo:** gestiona los espacios de estacionamiento final y la validacion de bloqueo.
- Andres (Integrante 4 - Controlador, carga y flujo de juego):
  - **CargadorNivel:** lee los archivos `.txt` (`nivel1.txt`, `nivel2.txt`, `nivel3.txt`) e instancia el tablero, las filas y los vehiculos dinamicamente.
  - **Vista:** implementacion de vista en consola ascii bajo `IVista`.
  - **Controlador:** coordina las clases del modelo, interpreta las acciones del jugador y maneja el ciclo principal de victoria y derrota.
- Mike (Integracion Grafica):
  - **VistaGrafica:** implementacion grafica en sfml 3 bajo `IVista`, renderizado de sprites, animaciones de movimiento, hud y pantallas de estado.

## Requisitos y Compilacion (Windows - SFML 3)

para compilar y ejecutar la version grafica en windows se requiere:

- **compilador:** winlibs mingw-w64 gcc 14.2.0 (ucrt 64-bit) con soporte para c++17, ubicado en `C:\mingw64`.
- **libreria grafica:** sfml 3.0.0 (version compatible con gcc 14.2.0 mingw ucrt 64-bit), ubicado en `C:\SFML`.

desde la terminal de powershell en la carpeta `bus-fever-party`, active el compilador, copie las librerias dinamicas `.dll` de sfml y ejecute el `Makefile`:

```powershell
$env:PATH = "C:\mingw64\bin;" + $env:PATH
Copy-Item C:\SFML\bin\*.dll .
mingw32-make SFML=C:/SFML run
```

nota: asegurese de ejecutar el programa desde la raiz de `bus-fever-party` para que encuentre correctamente las carpetas `niveles/` y `graphics/`. antes de realizar un `git push`, elimine los archivos binarios temporales generados (`.dll`, `.exe` y `.o`):

```powershell
Remove-Item *.dll, *.exe, *.o -ErrorAction SilentlyContinue
```

## Pruebas Unitarias

las pruebas usan `assert` y `minitest.h` sin depender de librerias externas. desde la raiz de `bus-fever-party`:

```bash
make -C tests test
```

compila y ejecuta `test_pasajeros_filas`, `test_parqueo_vehiculos`, `test_abordaje` y `test_vista_filas_zonas`. para limpiar los ejecutables de prueba:

```bash
make -C tests clean
```

## Documentacion General

| Archivo | Que es |
|---|---|
| `documentacion/requerimientos.md` | historias de usuario y criterios de aceptacion |
| `documentacion/diagrama_clases.puml` | diagrama de clases uml |
| `documentacion/crc.md` | documentacion crc (clases, responsabilidades y colaboradores) |

## Documentacion de Pasajeros, Parqueo y Abordaje

| Archivo | Que es |
|---|---|
| `documentacion/documentacion_crc.md` | fichas crc (incluye `GestorParqueo` y `CicloAbordaje`) |
| `documentacion/diagrama_clases_pasajeros_parqueo.puml` | subdiagrama uml de pasajeros y parqueo, version actual del codigo |
| `documentacion/informe_poo_solid_pasajeros_parqueo.md` | informe de poo y solid aplicado al modulo |