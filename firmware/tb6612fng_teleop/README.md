# Control por teclado · ESP32-S3 y dos TB6612FNG

Adaptación de las pruebas de dos motores y holonómica del L298N. Usa el
[controlador y los pines ya probados](../cupper_motor_controller/main/cupper_motor_controller.h)
con STBY compartido en GPIO 14. Conservá ambas carpetas dentro de firmware.

## Grabar y abrir la terminal

Elevá las ruedas y desconectá la alimentación de los motores antes de grabar.
Usá el conector USB nativo de la ESP32-S3. Cerrá cualquier monitor serie abierto.
Desde la raíz del repositorio ejecutá lo siguiente con ESP-IDF 5.5.

```bash
source ~/esp/activate-cupper.sh
cd firmware/tb6612fng_teleop
idf.py set-target esp32s3  # solo la primera vez
idf.py -p /dev/ttyACM0 flash
python -m serial.tools.miniterm /dev/ttyACM0 115200
```

Si cambia el puerto, consultá `ls -l /dev/serial/by-id/`. Pulsá espacio para
ver el estado y confirmar que las cuatro salidas están en cero antes de
alimentar los motores. Las teclas se envían sin Enter. Usá una terminal
dedicada y evitá pegar texto, ya que cada letra se interpreta como una orden.

| Tecla | Cuatro ruedas (inicial) | Dos ruedas delanteras |
|---|---|---|
| W / S | Avanzar / retroceder | Igual |
| A / D | Desplazamiento lateral mecanum | Girar izquierda / derecha |
| Q / E | Girar izquierda / derecha | Frenar |
| I / K | Sin acción | Izquierda adelante / atrás |
| O / L | Sin acción | Derecha adelante / atrás |
| 1 a 4 | Invertir delantera izq., delantera der., trasera izq., trasera der. | Igual |
| Z / X | Sin acción / frenar | Invertir izquierda / derecha |
| M / N | Subir / bajar 5 puntos, entre 10 y 100 % | Igual |
| T | Frenar y cambiar de modo | Igual |
| Espacio | Frenar | Frenar |

Arranca frenado al 60 % de velocidad seleccionada. Cuatro pulsaciones de M
seleccionan el 80 % probado. Los ajustes se pierden al reiniciar. Frená antes
de invertir una rueda. La pantalla muestra las órdenes enviadas, sin medir RPM.

Sin nuevas órdenes de movimiento el firmware frena tras 250 ms en cuatro ruedas
o 200 ms en dos, más el intervalo de lectura de unos 10 ms. Al mantener pulsada
una tecla puede haber una pausa antes de la repetición del teclado.
Para salir, pulsá espacio y después Ctrl+].

## Pruebas de la lógica sin conectar la placa

```bash
cc -Wall -Wextra -Werror test_controls.c -o /tmp/cupper-controls && /tmp/cupper-controls
```
