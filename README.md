# Comercio Fluvial
Práctica de la asignatura **Programación 2 (PRO2)** de la **UPC-FIB**.

## Descripción
Este proyecto implementa un sistema para gestionar el comercio entre ciudades situadas a lo largo de una cuenca fluvial (representada mediante un árbol binario). 
El sistema permite:
- Gestionar inventarios de productos en cada ciudad.
- Realizar viajes comerciales con un barco que navega por el río.
- Redistribuir mercancías entre las ciudades de la cuenca.
- Consultar estadísticas y estados de los productos.

## Estructura del Proyecto
- `program.cc`: Programa principal y controlador de la lógica.
- `Rio.hh/cc`: Representación de la cuenca fluvial utilizando un `BinTree`.
- `Ciudad.hh/cc`: Gestión de inventarios y necesidades de cada ciudad.
- `Producto.hh/cc`: Clase básica para la información de productos.
- `Cjt_Productos.hh/cc`: Catálogo que gestiona el conjunto global de productos.
- `Barco.hh/cc`: Lógica de navegación y transacciones comerciales del barco.

## Compilación y Ejecución
Para compilar el proyecto, utiliza el `Makefile` incluido:
```bash
make
```
Para ejecutar el programa con un archivo de entrada:

```bash
./program.exe < input.txt
```
Para limpiar los archivos de compilación:

```bash
make clear
```

## Documentación
El proyecto utiliza **Doxygen** para la generación de documentación técnica. 

Para generar la documentación:
```bash
doxygen Doxyfile
```
La documentación se generará en la carpeta `DOC/`. Para verla, abre el archivo `DOC/html/index.html` en tu navegador.

Desarrollado para la Facultat d'Informàtica de Barcelona (UPC).
