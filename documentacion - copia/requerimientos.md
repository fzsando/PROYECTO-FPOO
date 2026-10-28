# Requerimientos del proyecto Bus Fever Party

## HU-01: Cargar un nivel
- **Historia:** Como jugador, quiero que el juego cargue un nivel desde un archivo .txt, para empezar la partida con el tablero, los vehículos y los pasajeros ya definidos.
- **Criterios de aceptación:**
  1. Si el archivo existe y es válido, se crea el tablero con sus vehículos y la fila de pasajeros.
  2. Si el archivo no existe, se muestra un mensaje de error claro.
  3. Si hay vehículos superpuestos o fuera del tablero, se muestra error y no se inicia la partida.
- **Tareas:**
  - Leer el archivo línea por línea (Integrante 4).
  - Crear los objetos vehículo a partir de los datos (Integrante 2).
  - Crear la fila estática con los pasajeros (Integrante 3).

## HU-02: Seleccionar un vehículo
- **Historia:** Como jugador, quiero elegir un vehículo escribiendo su número, para moverlo hacia la zona de parqueo.
- **Criterios de aceptación:**
  1. Cada vehículo se muestra con un identificador visible.
  2. Si escribo un número que no existe, el juego me avisa y me vuelve a preguntar.
- **Tareas:**
  - Mostrar los identificadores en el tablero (Integrante 4).
  - Leer y validar la selección (Integrante 4).

## HU-03: Mover un vehículo
- **Historia:** Como jugador, quiero que el vehículo se desplace por su eje al presionar Enter, para acercarlo a la zona de parqueo.
- **Criterios de aceptación:**
  1. El vehículo solo se mueve en su eje (horizontal o vertical) y hacia adelante.
  2. Si hay otro vehículo en el camino, se detiene antes de chocar.
  3. Si el camino está libre hasta el borde, sale del tablero y ocupa una zona de parqueo libre.
  4. Si no hay zona libre, el vehículo no puede salir.
- **Tareas:**
  - Validar movimiento y colisiones (Integrante 2).
  - Asignar la zona de parqueo (Integrante 3).
  - Coordinar el flujo del movimiento (Integrante 4).

## HU-04: Pasar pasajeros de la fila estática a la fila rotatoria
- **Historia:** Como jugador, quiero que los pasajeros avancen solos de la fila estática a la fila rotatoria, para que siempre haya pasajeros listos para abordar.
- **Criterios de aceptación:**
  1. Al iniciar el nivel, la fila rotatoria se llena con los primeros pasajeros de la fila estática, hasta su capacidad.
  2. Solo el primer pasajero de la fila estática puede salir, y solo si hay un lugar libre en la rotatoria.
  3. Si la fila estática queda vacía, la rotatoria sigue funcionando con los pasajeros que tiene.
- **Tareas:**
  - Crear FilaEstatica con la secuencia de pasajeros (Integrante 3).
  - Crear FilaRotatoria de capacidad fija (Integrante 3).
  - Llenar la rotatoria al iniciar el nivel (Integrante 4).

## HU-05: Abordaje automático
- **Historia:** Como jugador, quiero que los pasajeros suban solos al vehículo estacionado de su color, para no tener que subirlos manualmente.
- **Criterios de aceptación:**
  1. Cada vez que un vehículo llega a una zona de parqueo, se revisa el pasajero en la posición de embarque.
  2. Si hay un vehículo estacionado del mismo color con asientos libres, el pasajero aborda y el primero de la fila estática ocupa su lugar.
  3. Si ningún vehículo lo puede recibir, la fila rotatoria gira una posición.
  4. El ciclo se repite hasta que ningún pasajero pueda abordar o no queden pasajeros.
- **Tareas:**
  - Validar coincidencia de color y asientos libres (Integrante 3).
  - Implementar rotar() y la posición de embarque (Integrante 3).
  - Coordinar el ciclo completo (Integrante 4).

## HU-06: Liberar la zona de parqueo
- **Historia:** Como jugador, quiero que un vehículo lleno se vaya de la zona de parqueo, para dejar el espacio libre a otros vehículos.
- **Criterios de aceptación:**
  1. Cuando los asientos ocupados igualan la capacidad, el vehículo abandona la zona.
  2. La zona queda marcada como libre y disponible.
- **Tareas:**
  - Detectar vehículo lleno (Integrante 2).
  - Liberar la zona (Integrante 3).

## HU-07: Ganar la partida
- **Historia:** Como jugador, quiero que el juego me avise cuando todos los pasajeros ya subieron a un vehículo, para saber que terminé el nivel.
- **Criterios de aceptación:**
  1. Si todos los pasajeros abordaron, el juego muestra un mensaje de victoria.
  2. Después del mensaje, la partida termina.
- **Tareas:**
  - Verificar si quedan pasajeros en ambas filas (Integrante 4).
  - Mostrar el mensaje (Integrante 4).

## HU-08: Perder la partida
- **Historia:** Como jugador, quiero que el juego me avise cuando el tráfico quede bloqueado, para saber que perdí el nivel.
- **Criterios de aceptación:**
  1. Si las 4 zonas están ocupadas y ningún pasajero de la rotatoria puede abordar ningún vehículo estacionado, el juego muestra un mensaje de derrota.
  2. Después del mensaje, la partida termina.
  3. Si hay una zona libre, la partida continúa aunque ningún pasajero pueda abordar en ese momento.
- **Tareas:**
  - Detectar el bloqueo (Integrantes 3 y 4).
  - Mostrar el mensaje (Integrante 4).

## HU-09: Ver el tablero y las filas en consola
- **Historia:** Como jugador, quiero ver en consola el tablero, las zonas de parqueo y las dos filas de pasajeros, para decidir qué vehículo mover.
- **Criterios de aceptación:**
  1. Cada vehículo se muestra con su identificador y color.
  2. Se muestran las 4 zonas de parqueo (libre u ocupada y por quién).
  3. Se muestra la fila rotatoria (resaltando el pasajero en embarque) y cuántos quedan en la estática.
  4. La pantalla se actualiza después de cada movimiento.
- **Tareas:**
  - Crear la Vista por consola (Integrante 4).
