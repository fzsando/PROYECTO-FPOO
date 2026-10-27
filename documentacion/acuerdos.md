# Acuerdos del equipo

## Convenciones
- Idioma de nombres: español.
- Clases en PascalCase (ejemplo: FilaRotatoria).
- Métodos en camelCase (ejemplo: moverVehiculo).
- Coordenadas: (0,0) arriba a la izquierda. X = columna, Y = fila.

## Formato de los niveles .txt

```
TABLERO 6 6
ROTATORIA 5

# VEHICULO id TIPO COLOR X Y DIRECCION LARGO CAPACIDAD
VEHICULO 1 CARRO ROJO   1 0 ARRIBA    2 4
VEHICULO 2 CARRO AZUL   3 2 DERECHA   2 4
VEHICULO 3 BUS   VERDE  0 3 ABAJO     3 6

PASAJEROS
ROJO 2
AZUL 4
ROJO 2
VERDE 6
```

Reglas:
- TABLERO filas columnas.
- ROTATORIA n: capacidad fija de la fila rotatoria.
- X Y: celda inicial del vehículo. Ocupa LARGO celdas hacia la derecha (horizontal) o hacia abajo (vertical).
- DIRECCION: ARRIBA, ABAJO, IZQUIERDA o DERECHA (eje y sentido de salida).
- TIPO: CARRO o BUS. Las 4 zonas de parqueo no se escriben.
- La suma de capacidades de los vehículos debe ser igual al total de pasajeros.
