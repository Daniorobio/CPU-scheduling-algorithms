# READ ME

Este proyecto implementa diferentes algoritmos de **planificación de CPU** utilizados en Sistemas Operativos.
El programa lee un archivo de entrada con los procesos y simula la ejecución utilizando distintos algoritmos de scheduling.

Los algoritmos implementados son:

* **FCFS / FIFO (First Come First Serve)**
* **SJF (Shortest Job First)**
* **PSJF (Preemptive Shortest Job First)**
* **RR (Round Robin)**

El proyecto está configurado para ejecutarse usando **Docker**, lo que permite compilar y ejecutar el programa sin instalar dependencias adicionales.

---

# Construir la imagen Docker

Desde la carpeta del proyecto ejecuta:

```
docker build -t sisop-scheduler:latest .
```

Esto compilará el programa dentro de un contenedor usando el `Makefile`.

---

# Ejecutar el simulador

El programa se ejecuta pasando como argumento un archivo de entrada.

Ejemplo:

```
docker run --rm -it sisop-scheduler:latest inputE01.txt
```

También puedes ejecutar con otros archivos de prueba:

```
docker run --rm -it sisop-scheduler:latest inputE02.txt
```

```
docker run --rm -it sisop-scheduler:latest inputE03.txt
```

---

# Ejemplo de uso

```
docker run --rm -it sisop-scheduler:latest inputE01.txt
```

Salida esperada:

El programa mostrará la simulación de los procesos utilizando los algoritmos implementados y calculará métricas como:

* **CT** → Completion Time
* **TAT** → Turnaround Time
* **WT** → Waiting Time
* **RT** → Response Time

---

# Autores

* Esteban David Muñoz Bautista
* Daniel Felipe Barrera Zapata
* Daniela Orobio Cerquera

