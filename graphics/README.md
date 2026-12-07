# Parte gráfica (SFML 3)

Módulo que dibuja el juego: fila rotatoria, pasajeros que faltan de cada color,
zonas de parqueo, tablero, vehículos (con cuántos pasajeros caben) y mensajes
(avisos, victoria, derrota). Además **anima** los cambios: el vehículo elegido avanza
recto por su carril, y los vehículos llenos se van de su zona.

**La parte gráfica no decide nada del juego.** No valida movimientos ni detecta la
victoria o la derrota: eso lo hacen el `Controlador` y el modelo. La vista solo
**muestra** el estado y los mensajes que le piden, y **devuelve** el número de
vehículo que eligió el jugador.

| Inicio | Aviso | Derrota | Victoria |
|---|---|---|---|
| ![](../documentacion/capturas_graficos/1_inicial.png) | ![](../documentacion/capturas_graficos/2_aviso.png) | ![](../documentacion/capturas_graficos/3_derrota.png) | ![](../documentacion/capturas_graficos/4_victoria.png) |

## Compilar y probar

Se necesita **SFML 3**, la misma versión que ya usaba el código anterior de esta rama.

```bash
cd graphics
make run
```

La demo (`test_graphics.cpp`) usa una lógica **falsa**, solo para probar los gráficos:
- Haz clic en un vehículo, o escribe su número + Enter. El vehículo avanza recto hasta
  chocar o hasta salir del tablero.
- Si sale, se estaciona, suben los pasajeros de su color y, cuando se llena, se va.
- Saca los 6 vehículos para ganar (por ejemplo, en el orden 1, 6, 3, 2, 4, 5).
- Escribe `0` + Enter para ver la pantalla de derrota.

## Menú principal y flujo del juego completo

El juego completo (con el modelo y el `Controlador` reales) se compila desde la raíz
del repositorio con `make run`. Arranca en el menú (`PantallaMenu`):

- **Iniciar**: juega desde el nivel 1. **Seleccionar nivel**: elige el nivel 1, 2 o 3.
  **Salir** (o Escape): termina el programa.
- Al terminar una partida (victoria o derrota, y luego una tecla o un clic) se vuelve al menú.
- Durante la partida, **Escape** (sin un número a medio escribir) abandona la partida y
  vuelve al menú.
- Cerrar cualquier ventana con la **X** termina el programa.

El ciclo vive en `main.cpp`: el menú devuelve lo que eligió el jugador (`ResultadoMenu`)
y por cada partida se crea una `VistaGrafica` y un `Controlador` nuevos. Igual que
`PantallaJuego`, el menú no decide nada del juego.

## Cómo se aplican los principios de POO

### Abstracción
- `ElementoGrafico` es una **clase abstracta** con el método virtual puro
  `dibujar()`. Todo lo que aparece en pantalla hereda de ella.
- `VehiculoGrafico`, `Mensaje` y `MensajeFinal` también son abstractas: definen
  *qué* se hace y dejan el *cómo* a sus hijas.
- `PantallaJuego` esconde todo SFML: quien la use solo llama a `actualizar()`,
  `mostrarMensaje()` y `pedirSeleccion()`.

### Polimorfismo
- `VehiculoEnMovimiento` (la animación) también es un `ElementoGrafico`, así que la
  pantalla la actualiza y la dibuja igual que a todo lo demás.
- `PantallaJuego` guarda la escena en un
  `std::vector<std::unique_ptr<ElementoGrafico>>` y la dibuja con un solo ciclo:
  ```cpp
  for (const auto& elemento : escena)
      elemento->dibujar(destino);   // cada uno se dibuja a su manera
  ```
- `CarroGrafico` y `BusGrafico` sobrescriben `dibujarCarroceria()`. `VehiculoGrafico`
  hace los pasos comunes (sombra, resaltado, flecha y número), siguiendo el patrón
  *método plantilla*.
- `MensajeVictoria` y `MensajeDerrota` sobrescriben `titulo()` y `colorPrincipal()`.
- Las fábricas `crearVehiculoGrafico()` y `crearMensaje()` son el único lugar que
  conoce las clases concretas.

### Modularidad
- Un `.h` y un `.cpp` por clase, y cada una tiene una sola responsabilidad.
- El módulo **no incluye nada de `modelo/`**. Recibe el estado en estructuras
  simples (`DatosGraficos.h`: `EstadoGrafico`, `DatosVehiculo`, `DatosZona`,
  `DatosFilas`, `DatosGrupo`). Así se puede probar sin la lógica, y si el modelo cambia por dentro
  no hay que tocar los gráficos.
- `Colores`, `Medidas` y `Recursos` concentran la paleta, la distribución de la
  pantalla y la carga de texturas y fuente.

## Jerarquía de clases

```
ElementoGrafico (abstracta)
 ├── Fondo
 ├── TableroGrafico
 ├── ZonaParqueoGrafica      (contiene un VehiculoGrafico)
 ├── FilasPasajerosGrafica   (contiene PasajeroGrafico)
 ├── GruposPasajerosGrafica  (pasajeros que faltan por color)
 ├── PasajeroGrafico
 ├── VehiculoEnMovimiento    (animación; contiene un VehiculoGrafico)
 ├── VehiculoGrafico (abstracta)
 │    ├── CarroGrafico
 │    └── BusGrafico
 └── Mensaje (abstracta)
      ├── MensajeAviso
      └── MensajeFinal (abstracta)
           ├── MensajeVictoria
           └── MensajeDerrota

PantallaJuego   → ventana; arma la escena, anima los cambios y la dibuja
```

## Animaciones: la vista no decide nada

`PantallaJuego::actualizar(estado)` compara el estado nuevo con el anterior y anima
**solo la diferencia**:

| Qué cambió entre los dos estados | Qué se ve |
|---|---|
| Un vehículo del tablero está en otra celda | Se desliza recto hasta la nueva celda (se detuvo antes de chocar) |
| Un vehículo ya no está en el tablero | Avanza recto en su dirección y desaparece por el borde |
| Una zona ya no tiene el vehículo que tenía | El vehículo se va hacia arriba (se llenó) |

Por eso el Controlador debe llamar a `actualizar()` **después de cada paso**: después
de mover, después del abordaje y después de liberar las zonas. Con `pausa(segundos)`
se puede dejar la pantalla quieta un momento para que se vea el abordaje, y con
`setAnimaciones(false)` se desactivan las animaciones.

## Cómo conectarlo con el Controlador (`IVista`)

En el diagrama de clases, el `Controlador` usa un `IVista*`. Se puede crear una
`VistaGrafica` que implemente `IVista` usando `PantallaJuego`. Así el Controlador
funciona igual con la vista de consola o con la gráfica, y eso también es
polimorfismo. Un ejemplo de cómo podría quedar, a ajustar según cómo quede `IVista`:

```cpp
class VistaGrafica : public IVista {
public:
    void mostrarTablero(Tablero& t) override {
        estado.filas = t.getFilas();
        estado.columnas = t.getColumnas();
        estado.vehiculos.clear();
        for (Vehiculo* v : t.getVehiculos()) {
            DatosVehiculo d;
            d.id = v->getId();
            d.color = v->getColor();
            d.x = v->getX();
            d.y = v->getY();
            d.direccion = direccionDesdeTexto(v->getDireccion());
            d.largo = v->getLargo();
            d.capacidad = v->getCapacidad();
            d.ocupados = v->getOcupados();
            d.tipo = (d.largo >= 3) ? TipoVehiculo::Bus : TipoVehiculo::Carro; // o un getTipo()
            estado.vehiculos.push_back(d);
        }
        pantalla.actualizar(estado);
    }
    // mostrarZonas y mostrarFilas: igual, llenando estado.zonas, estado.filasPasajeros
    // y estado.grupos (cuantos pasajeros faltan de cada color).

    void mostrarMensaje(std::string m) override {
        pantalla.mostrarMensaje(TipoMensaje::Aviso, m);
    }
    int pedirSeleccion() override {
        return pantalla.pedirSeleccion();   // -1 si cerraron la ventana
    }

private:
    PantallaJuego pantalla;
    EstadoGrafico estado;
};
```

Para la victoria y la derrota se llama a `pantalla.mostrarMensaje(TipoMensaje::Victoria, ...)`
o a `TipoMensaje::Derrota`, y después a `pantalla.esperarCierre()`. Para eso
`IVista` podría tener `mostrarVictoria()` y `mostrarDerrota()`, o un parámetro con
el tipo de mensaje.

### Lo que la vista necesita del modelo
Para llenar `EstadoGrafico`, las clases del modelo necesitan **getters** que
todavía no existen:
- `Vehiculo`: `getId()`, `getColor()`, `getX()`, `getY()`, `getDireccion()`,
  `getLargo()`, `getCapacidad()`, `getOcupados()` (y quizá `getTipo()`).
- `Tablero`: `getVehiculos()`.
- `FilaRotatoria`: acceso a los puestos (por ejemplo `getPasajeros()`) y
  `getPosicionEmbarque()`.
- `ZonaParqueo`: `getNumero()` (ya tiene `estaLibre()` y `getVehiculo()`).

## Rutas de recursos
Las texturas (`textures/`) y la fuente (`fuentes/`) se buscan relativas a la
carpeta indicada con `Recursos::setCarpeta(...)`. Por defecto es `"graphics/"`,
o sea, el programa se ejecuta desde la raíz del repositorio. La demo usa `"./"`
porque se ejecuta dentro de `graphics/`.

La fuente es DejaVu Sans Bold, de licencia libre.

Se uso Claude code para la realizacion de la arquitectura, hacer el archivo README.md, el Makefile, etc.
