/**
 * @file Barco.cc
 * @brief Implementación de la clase Barco.
 */
#include "Barco.hh" 

using namespace std;


//# Constructores #//

Barco::Barco() 
{
    pair<int, int> p_comprar (0,0);
    pair<int, int> p_vender (0,0);
    viajes = list<string> ();
}  

//# Consultores #//

pair<int,int> Barco::consultar_comprar() const 
{
    return p_comprar;
}
    
pair<int,int> Barco::consultar_vender() const 
{
    return p_vender;
}

//# Modificadores #//

void Barco::reiniciar() 
{
    viajes = list<string> ();
}

void Barco::modificar_barco(Cjt_Productos& c_p) 
{ 
    int id_prod1, cantidad1, id_prod2, cantidad2;
    cin >> id_prod1 >> cantidad1 >> id_prod2 >> cantidad2;
    if (not c_p.existe(id_prod1) or not c_p.existe(id_prod2)) cout << "error: no existe el producto" << endl;
    else if (id_prod1 == id_prod2) cout << "error: no se puede comprar y vender el mismo producto" << endl;
    else {
        p_comprar.first = id_prod1;
        p_comprar.second = cantidad1;
        p_vender.first = id_prod2;
        p_vender.second = cantidad2;
    }
}

void Barco::agregar_viaje(string s) 
{
    viajes.push_back(s);
}
    
//# Lectura i escritura #//

void Barco::leer_barco() 
{
    cin >> p_comprar.first >> p_comprar.second;
    cin >> p_vender.first >> p_vender.second;

}

void Barco::escribir() 
{
    cout << p_comprar.first << ' ' << p_comprar.second;
    cout << ' ' << p_vender.first << ' ' << p_vender.second << endl;
    for (list<string>::iterator it = viajes.begin(); it != viajes.end(); ++it) {
        cout << (*it) << endl;
    }
}  