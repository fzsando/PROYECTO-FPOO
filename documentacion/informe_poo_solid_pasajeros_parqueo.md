# Informe técnico (sección: pasajeros, zonas de parqueo y abordaje)

Cubre las clases `Pasajero`, `FilaEstatica`, `FilaRotatoria`, `ZonaParqueo`, `GestorParqueo`, `CicloAbordaje` y la parte de `Vehiculo` que sube pasajeros.

## Pilares de POO

**Abstracción.** `Vehiculo` es una clase abstracta: define qué sabe hacer un vehículo (subir pasajeros, decir si está lleno, dar su tipo) y deja a `Carro` y `Bus` indicar `getTipo()`. Quien usa un vehículo no necesita saber si es carro o bus.

**Encapsulamiento.** Todos los atributos son privados. La `FilaRotatoria` no deja tocar sus puestos desde afuera: solo se agrega, se saca el pasajero en embarque o se rota. Si el controlador necesita ver los puestos usa `colores()`, que devuelve una copia. `ZonaParqueo` no expone el puntero: `ocupar()` rechaza un segundo vehículo mientras esté ocupada, así nunca queda en un estado inválido.

**Herencia.** `Carro` y `Bus` heredan de `Vehiculo` los datos y el comportamiento de abordaje y solo definen su largo, su tipo y su capacidad por defecto.

**Polimorfismo.** `ZonaParqueo`, `GestorParqueo` y `CicloAbordaje` trabajan con `Vehiculo*`: el mismo código sube pasajeros a un carro o a un bus. `CicloAbordaje` también recibe la función `AlCambiar`, de modo que la misma regla funciona con la vista de consola o la gráfica (a través de `IVista`).

## Principios SOLID

| Principio | Dónde se aplica |
|---|---|
| **S**: responsabilidad única | `ZonaParqueo` maneja un puesto; `GestorParqueo` maneja las 4 zonas; `CicloAbordaje` aplica la regla de abordaje; `Controlador` solo coordina. Antes toda esa lógica iba a estar mezclada en el `Controlador`. |
| **O**: abierto/cerrado | Un nuevo tipo de vehículo (por ejemplo, una moto) se agrega con una nueva hija de `Vehiculo`, sin tocar `GestorParqueo`, `ZonaParqueo` ni `CicloAbordaje`. |
| **L**: sustitución de Liskov | Cualquier `Carro` o `Bus` puede usarse donde se espera un `Vehiculo`; las pruebas (`test_parqueo_vehiculos`) lo comprueban con `Vehiculo*`. |
| **I**: segregación de interfaces | `CicloAbordaje` solo depende de lo que necesita de cada clase (por ejemplo, de `FilaRotatoria` solo usa `colores`, `rotar` y el pasajero en embarque) y recibe las filas como `const&` cuando solo las consulta. La vista se usa a través de `IVista`. |
| **D**: inversión de dependencias | El `Controlador` depende de `IVista`, no de `Vista`. `CicloAbordaje` no conoce ninguna vista: avisa los cambios con una función que le pasan. |

## Decisiones de diseño

- **Pasajero vacío (color "").** Representa un puesto libre. Evita punteros nulos y excepciones al sacar de una fila vacía. `agregarPasajero` no acepta pasajeros vacíos.
- **Terminación del ciclo.** `ejecutar` solo gira la rotatoria si algún pasajero puede abordar (`puedeAbordarAlguno`). Por eso a lo sumo gira `capacidad` posiciones antes de cada abordaje y nunca se queda en un bucle infinito. Si nadie puede abordar no gira (una vuelta completa dejaría la fila igual).
- **Quién borra los vehículos.** `CicloAbordaje` solo devuelve los vehículos despachados; el `Controlador` los borra (`delete`) porque ya salieron del tablero y de su zona.
- **Capacidad.** Viene del archivo de nivel; los valores 16 y 40 solo se usan si el nivel no da una capacidad válida.

## Pruebas

Las pruebas con `assert` están en `tests/` (`make -C tests test`). Cubren cada método de las clases anteriores, el ciclo de abordaje completo con las reglas del enunciado (llenado inicial, el primero de la estática ocupa el puesto libre, giro hasta encontrar a quien aborda, despacho del vehículo lleno, victoria, bloqueo y rotatoria con huecos) y la carga de los tres niveles.
