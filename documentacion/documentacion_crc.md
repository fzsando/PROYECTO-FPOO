# Documentación CRC - Bus Fever Party

Cada tarjeta indica: clase, responsabilidades (qué hace) y colaboradores (con quién trabaja).

## Vehiculo (abstracta)
- **Responsabilidades:**
  - Guardar los datos comunes de un vehículo: posición, orientación, largo, ancho y color.
  - Permitir subir pasajeros (subirPasajeros).
  - Ofrecer getters y setters de posición y sus datos.
  - Definir getCapacidad() como método abstracto (cada hijo lo implementa).
- **Colaboradores:** Carro, Bus, Pasajero, Tablero, ZonaParqueo

## Carro
- **Responsabilidades:**
  - Ser un vehículo pequeño (largo 2, ancho 1).
  - Implementar su propia capacidad (getCapacidad).
- **Colaboradores:** Vehiculo, Tablero

## Bus
- **Responsabilidades:**
  - Ser un vehículo mediano o grande (largo 3, ancho 1).
  - Implementar su propia capacidad (getCapacidad).
- **Colaboradores:** Vehiculo, Tablero

## Tablero
- **Responsabilidades:**
  - Guardar las dimensiones del tablero y la lista de vehículos.
  - Detectar colisiones entre vehículos.
  - Validar que un movimiento sea posible (esta responsabilidad ya no es del vehículo) y saber si un vehículo salió del tablero.
- **Colaboradores:** Vehiculo, Controlador

## Pasajero
- **Responsabilidades:**
  - Guardar el color del pasajero.
- **Colaboradores:** FilaEstatica, FilaRotatoria, Vehiculo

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
  - Definir lo que debe saber hacer cualquier vista: mostrar tablero, filas, zonas y mensajes, y pedir la selección del jugador.
- **Colaboradores:** Controlador, Vista

## Vista
- **Responsabilidades:**
  - Mostrar el juego por consola.
  - Leer la selección del jugador.
  - Implementar la interfaz IVista.
- **Colaboradores:** IVista, Controlador

## CargadorNivel
- **Responsabilidades:**
  - Leer el archivo .txt del nivel.
  - Convertir lo leído en tablero, vehículos y fila de pasajeros.
  - Avisar con un error claro si el archivo no es válido.
- **Colaboradores:** Controlador, Tablero, Vehiculo, FilaEstatica
