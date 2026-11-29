# Documentación CRC - Bus Fever Party

Cada tarjeta indica: clase, responsabilidades (qué hace) y colaboradores (con quién trabaja).

## Vehiculo (abstracta)
- **Responsabilidades:**
  - Guardar los datos comunes de un vehículo: id, posición, orientación, largo, ancho, color y capacidad (que llega del nivel).
  - Llevar la cuenta de pasajeros a bordo y decir si está lleno (estaLleno, getOcupados).
  - Subir un pasajero solo si es de su color y hay asientos libres (subirPasajeros).
  - Ofrecer getters y setters de posición y sus datos.
  - Definir getTipo() como método abstracto (cada hijo lo implementa).
- **Colaboradores:** Carro, Bus, Pasajero, Tablero, ZonaParqueo, GestorParqueo, CicloAbordaje

## Carro
- **Responsabilidades:**
  - Ser un vehículo pequeño (largo 2, ancho 1).
  - Implementar getTipo() ("CARRO") y usar la capacidad del nivel (16 por defecto si no es válida).
- **Colaboradores:** Vehiculo, Tablero

## Bus
- **Responsabilidades:**
  - Ser un vehículo mediano o grande (largo 3, ancho 1).
  - Implementar getTipo() ("BUS") y usar la capacidad del nivel (40 por defecto si no es válida).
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
  - Indicar si es el pasajero vacío (color ""), que representa un puesto libre.
- **Colaboradores:** FilaEstatica, FilaRotatoria, Vehiculo, CicloAbordaje

## FilaEstatica
- **Responsabilidades:**
  - Guardar la secuencia completa de pasajeros en su orden exacto.
  - Entregar solo el primer pasajero (no rota); si está vacía entrega el pasajero vacío.
  - Informar si está vacía y cuántos quedan.
- **Colaboradores:** Pasajero, CicloAbordaje, Controlador, CargadorNivel

## FilaRotatoria
- **Responsabilidades:**
  - Guardar pasajeros en puestos de capacidad fija (puesto libre = pasajero vacío).
  - Rotar una posición a la vez (cambia el puesto en embarque).
  - Entregar y sacar el pasajero que está en la posición de embarque.
  - Recibir un pasajero nuevo en el primer puesto libre, empezando por el de embarque.
  - Informar sus colores, cuántos puestos están ocupados y si está llena o vacía.
- **Colaboradores:** Pasajero, CicloAbordaje, Controlador, AdaptadorFilas

## ZonaParqueo
- **Responsabilidades:**
  - Saber si está libre u ocupada y guardar qué vehículo la ocupa.
  - Rechazar un segundo vehículo mientras esté ocupada (ocupar devuelve false).
  - Liberarse cuando el vehículo se llena.
  - Conocer su número (1 a 4).
- **Colaboradores:** Vehiculo, GestorParqueo

## GestorParqueo
- **Responsabilidades:**
  - Administrar las 4 zonas de parqueo (numeradas de 1 a 4).
  - Estacionar un vehículo en la primera zona libre y liberar la zona de un vehículo.
  - Informar si hay zona libre, cuántas están ocupadas y si están todas ocupadas.
  - Buscar el vehículo estacionado de un color con asientos libres.
- **Colaboradores:** ZonaParqueo, Vehiculo, CicloAbordaje, Controlador

## CicloAbordaje
- **Responsabilidades:**
  - Llenar la fila rotatoria con los primeros pasajeros de la estática al iniciar el nivel.
  - Ejecutar el ciclo de abordaje: el pasajero en embarque sube al vehículo estacionado de su color; si nadie puede, la rotatoria gira; el primero de la estática ocupa el puesto libre.
  - Despachar (liberar la zona de) el vehículo que completa su capacidad.
  - Decidir la victoria (ambas filas vacías) y el bloqueo (4 zonas ocupadas y nadie puede abordar).
- **Colaboradores:** FilaEstatica, FilaRotatoria, GestorParqueo, Vehiculo, Controlador

## Controlador
- **Responsabilidades:**
  - Coordinar el flujo del juego (iniciar, procesar selecciones, mover vehículos).
  - Aplicar las reglas apoyándose en CicloAbordaje: ciclo de abordaje, victoria y derrota.
  - Pedir a la vista que muestre los cambios.
- **Colaboradores:** Tablero, FilaEstatica, FilaRotatoria, GestorParqueo, CicloAbordaje, IVista, CargadorNivel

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
