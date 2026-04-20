/** @mainpage Comercio fluvial.

El programa principal se encuentra en el módulo <em>program.cc</em>.
En base a los datos proporcionados por el enunciado, he considerado necesario la existencia de 5 clases:
<ul>
	<li>Producto</li>
	<li>Cjt_Productos</li>
	<li>Ciudad</li>
	<li>Rio</li>
	<li>Barco</li>
</ul>
*/

/** @file program.cc
 	@brief Programa principal para la práctica de PRO2: <em>Comercio Fluvial</em>.

	Como bien da a entender el enunciado, se supone que los datos leídos siempre son correctos, de modo que no se incluyen comprobaciones al respecto.
*/

//Puede que se hayan escrito includes redundantes, para mejor comprensión de las clases que intervienen;
//en algunos ficheros .hh de la documentación de las clases ocurre lo mismo;
#ifndef NO_DIAGRAM
#include <iostream>
#endif

#include "Cjt_Productos.hh"
#include "Ciudad.hh"
#include "Rio.hh" 
#include "Barco.hh"   
using namespace std;  

/** @brief Programa principal para la práctica de PRO2: <em>Comercio Fluvial</em>.
 * 
 * Es un índice donde podremos seleccionar cualquiera de las opciones que hay para realizar diferentes operaciones en una cuenca fluvial. Una vez el comando sea 'fin' acabará el 
 * programa. 
*/
int main() 
{
    string comando;
    Cjt_Productos c_p;
    Rio cuenca;
    Barco barco;

    int cantidad_p;
    cin >> cantidad_p;
    c_p.agregar_productos(cantidad_p, 1); 
    cuenca.leer_rio();
    barco.leer_barco();
    
    cin >> comando;
    while (comando != "fin") {
        string id_ciudad;
        int id_producto;
        
        if (comando == "//") { 
            string s;
            getline(cin,s);

        } else if (comando == "leer_rio" or comando == "lr") { 
            cout << '#' << comando << endl;
            cuenca.leer_rio(); 
            barco.reiniciar();
            
        } else if (comando == "leer_inventario" or comando == "li") {
            cin >> id_ciudad;
            cout << '#' << comando << ' ' << id_ciudad << endl;
            cuenca.leer_inventario(id_ciudad, c_p);

        } else if (comando == "leer_inventarios" or comando == "ls") {
            cin >> id_ciudad;
            cout << '#' << comando << endl;
            while (id_ciudad != "#") {
               cuenca.leer_inventario(id_ciudad, c_p);
               cin >> id_ciudad; 
            }

        } else if (comando == "modificar_barco" or comando == "mb") {
            cout << '#' << comando << endl;
            barco.modificar_barco(c_p);

        } else if (comando == "escribir_barco" or comando == "eb") { 
            cout << '#' << comando << endl;
            barco.escribir();

        } else if (comando == "consultar_num" or comando == "cn") {
            cout << '#' << comando << endl;
            cout << c_p.consultar_num_prod() << endl;

        } else if (comando == "agregar_productos" or comando == "ap") { 
            int cantidad_p;
            cin >> cantidad_p;
            cout << '#' << comando << ' ' << cantidad_p << endl;
            int id_valido = c_p.ultimo_id() + 1;
            c_p.agregar_productos(cantidad_p, id_valido);

        } else if (comando == "escribir_producto" or comando == "ep") {
            cin >> id_producto;
            cout << '#' << comando  << ' ' << id_producto << endl;
            c_p.escribir_producto(id_producto);

        } else if (comando == "escribir_ciudad" or comando == "ec") {
            cin >> id_ciudad;
            cout << '#' << comando << ' ' << id_ciudad << endl;
            cuenca.escribir_ciudad(id_ciudad);

        } else if (comando == "poner_prod" or comando == "pp") {
            cin >> id_ciudad >> id_producto;
            cout << '#' << comando << ' ' << id_ciudad << ' ' << id_producto << endl;
            cuenca.poner_producto(id_ciudad, id_producto, c_p);

        } else if (comando == "modificar_prod" or comando == "mp") {
            cin >> id_ciudad >> id_producto;
            cout << '#' << comando << ' ' << id_ciudad << ' ' << id_producto << endl;
            cuenca.modificar_producto(id_ciudad, id_producto, c_p);

        } else if (comando == "quitar_prod" or comando == "qp") {
            cin >> id_ciudad >> id_producto;
            cout << '#' << comando << ' ' << id_ciudad << ' ' << id_producto << endl;
            cuenca.quitar_producto(id_ciudad, id_producto, c_p);

        } else if (comando == "consultar_prod" or comando == "cp") {
            cin >> id_ciudad >> id_producto;
            cout << '#' << comando << ' ' << id_ciudad << ' ' << id_producto << endl;
            cuenca.consultar_producto(id_ciudad, id_producto, c_p);

        } else if (comando == "comerciar" or comando == "co") { 
            string id_ciudad2;
            cin >> id_ciudad >> id_ciudad2;
            cout << '#' << comando << ' ' << id_ciudad << ' ' << id_ciudad2 << endl;
            cuenca.comerciar(id_ciudad, id_ciudad2, c_p);

        } else if (comando == "redistribuir" or comando == "re") { 
            cout << '#' << comando << endl;
            cuenca.redistribuir(c_p); 

        } else if (comando == "hacer_viaje" or comando == "hv") { 
            cout << '#' << comando << endl;
            cuenca.hacer_viaje(barco, c_p);
        }
        
        cin >> comando;
    }
}