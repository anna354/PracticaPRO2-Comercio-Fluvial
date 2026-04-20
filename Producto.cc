/**
 * @file Producto.cc
 * @brief Implementación de la clase Producto.
*/

#include "Producto.hh"


//# Constructores #//

Producto::Producto() 
{
    peso = volumen = 0;
}

Producto::Producto(int peso, int volumen) 
{
    this->peso = peso;
    this->volumen = volumen;
}
    
//# Consultores #//

int Producto::consultar_peso() const 
{
    return peso;
}  

int Producto::consultar_vol() const 
{
    return volumen;
}  

//# Modificadores #//

//# Lectura i escriptura #//

void Producto::leer() 
{
    cin >> peso >> volumen;
}

void Producto::escribir() const 
{
    cout << peso << " " << volumen << endl;
} 