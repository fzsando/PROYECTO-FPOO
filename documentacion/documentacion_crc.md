# Documentación CRC - Bus Fever Party

Cada tarjeta indica: clase, responsabilidades (qué hace) y colaboradores (con quién trabaja).

## Vehiculo (abstracta)
- **Responsabilidades:**
  - Guardar los datos comunes de un vehículo: id, color, posición, dirección, largo y capacidad.
  - Saber cuántos pasajeros tiene y si está lleno.
  - Definir cómo se mueve (cada hijo lo redefine).
- **Colaboradores:** Carro, Bus, Tablero, ZonaParqueo

## Carro
- **Responsabilidades:**
  - Ser un vehículo pequeño.
  - Implementar su propio movimiento (mover).
- **Colaboradores:** Vehiculo, Tablero

## Bus
- **Responsabilidades:**
  - Ser un vehículo mediano o grande.
  - Implementar su propio movimiento (mover).
- **Colaboradores:** Vehiculo, Tablero

## Tablero
- **Responsabilidades:**
  - Guardar las dimensiones del tablero y la lista de vehículos.
  - Detectar colisiones entre vehículos.
  - Validar que un movimiento sea posible y saber si un vehículo salió del tablero.
- **Colaboradores:** Vehiculo, Controlador

## Pasajero
- **Responsabilidades:**
  - Guardar el color del pasajero.
- **Colaboradores:** FilaEstatica, FilaRotatoria

## FilaEstatica
- **Responsabilidades:**
  - Guardar la secuencia completa de pasajeros en su orden exacto.
  - Entregar solo el primer pasajero (no rota).
  - Informar si está vacía y cuántos quedan.
- **Colaboradores:** Pasajero, FilaRotatoria, Controlador

## FilaRotatoria
- **Responsabilidades:**
  - Guardar pasajeros con capacidad fija.
  - Rotar una posición a la vez.
  - Entregar el pasajero que está en la posición de embarque.
  - Recibir un pasajero nuevo cuando hay un lugar libre.
- **Colaboradores:** Pasajero, FilaEstatica, Controlador

## ZonaParqueo
- **Responsabilidades:**
  - Saber si está libre u ocupada.
  - Guardar qué vehículo la ocupa.
  - Liberarse cuando el vehículo se llena.
- **Colaboradores:** Vehiculo, Controlador

## Controlador
- **Responsabilidades:**
  - Coordinar el flujo del juego (iniciar, procesar selecciones, mover vehículos).
  - Aplicar las reglas: ciclo de abordaje, victoria y derrota.
  - Pedir a la vista que muestre los cambios.
- **Colaboradores:** Tablero, FilaEstatica, FilaRotatoria, ZonaParqueo, IVista, CargadorNivel

## IVista (interfaz)
- **Responsabilidades:**
  - Definir lo que debe saber hacer cualquier vista:
