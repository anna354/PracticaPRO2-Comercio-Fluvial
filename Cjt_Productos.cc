/**
 * @file Cjt_Productos.cc
 * @brief Implementación de la clase Cjt_Productos.
 */
#ifndef NO_DIAGRAM
#include <map>
#endif
#include "Cjt_Productos.hh"

using namespace std;


//# Constructores #//

Cjt_Productos::Cjt_Productos() 
{
    productos = map<int,Producto> ();
}

//# Consultores #//

Producto Cjt_Productos::acceder_p(int id) const 
{
    return productos.at(id); 
}

int Cjt_Productos::consultar_peso(int id_producto) const 
{
    return productos.at(id_producto).consultar_peso();
}

int Cjt_Productos::consultar_vol(int id_producto) const 
{
    return productos.at(id_producto).consultar_vol();
}

bool Cjt_Productos::existe(int id_producto) const 
{
    return productos.count(id_producto);
} 
    
int Cjt_Productos::consultar_num_prod() const 
{
    return productos.size(); 
}

int Cjt_Productos::ultimo_id() 
{ 
    map<int,Producto>::iterator iterador_final = productos.end(); 
    --iterador_final; 
    return (*iterador_final).first; // key del ultimo producto del mapa (key=id_producto)
        
}

//# Modificadores #//

void Cjt_Productos::agregar_productos(int cantidad_p, int id_valido) 
{
    for (int i = 0; i < cantidad_p; ++i) {
        productos[id_valido].leer(); 
        ++id_valido;
    }   
}
    
//# Lectura i escritura #//

void Cjt_Productos::escribir_producto(int id_producto) const 
{
   if (not (existe(id_producto))) cout << "error: no existe el producto" << endl;
    else {
        cout << id_producto << ' ';
        productos.at(id_producto).escribir(); 
    }
}