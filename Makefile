FLAGS = -fno-extended-identifiers -D_JUDGE_ -D_GLIBCXX_DEBUG  -O2 -Wall -Wextra -Werror -Wno-sign-compare -std=c++11

CC_s = program.cc Producto.cc Cjt_Productos.cc Ciudad.cc Rio.cc Barco.cc
HH_s = Producto.hh Cjt_Productos.hh Ciudad.hh Rio.hh Barco.hh

program.exe: program.o Producto.o Cjt_Productos.o Ciudad.o Rio.o Barco.o
	g++ -o program.exe program.o Producto.o Cjt_Productos.o Ciudad.o Rio.o Barco.o $(FLAGS)

program.o: program.cc Cjt_Productos.hh Rio.hh Barco.hh Ciudad.hh
	g++ -c program.cc $(FLAGS)

Producto.o: Producto.cc
	g++ -c Producto.cc $(FLAGS)

Cjt_Productos.o: Cjt_Productos.cc Producto.hh
	g++ -c Cjt_Productos.cc $(FLAGS)

Ciudad.o: Ciudad.cc Cjt_Productos.hh
	g++ -c Ciudad.cc $(FLAGS)

Rio.o: Rio.cc Ciudad.hh Barco.hh BinTree.hh
	g++ -c Rio.cc $(FLAGS)

Barco.o: Barco.cc Cjt_Productos.hh
	g++ -c Barco.cc $(FLAGS)

clear:
	rm -f *.o
	rm -f *.exe
	rm -f *.tar

practica tar:
	tar -cvf practica.tar $(CC_s) $(HH_s) Makefile html.zip Justificacion_Practica.pdf
