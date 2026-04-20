/**
 * @file Ciudad.cc
 * @brief Implementación de la clase Ciudad.
 */
#include <map>
#include "Ciudad.hh" 

using namespace std;


//# Constructores #//

Ciudad::Ciudad() 
{
    inventario = map<int,pair<int,int>> (); 
    peso_total = volumen_total = 0;
}

//# Consultores #//

bool Ciudad::existe_prod(int id_producto) const 
{
    return inventario.count(id_producto);    
}

int Ciudad::consultar_p_tienen(int id_producto) const 
{
    return inventario.at(id_producto).first ;
}

int Ciudad::consultar_p_necesitan(int id_producto) const 
{
    return inventario.at(id_producto).second;
}
    
//# Modificadores #//

void Ciudad::poner_producto(int id_producto,int tiene, int necesita, Cjt_Productos& c_p) 
{
    inventario[id_producto].first = tiene;
    inventario[id_producto].second = necesita;
    
    peso_total += tiene * c_p.acceder_p(id_producto).consultar_peso();
    volumen_total += tiene * c_p.acceder_p(id_producto).consultar_vol();
    escribir_pes_vol();
}   
    
void Ciudad::modificar_producto(int id_producto, int tiene, int necesita, Cjt_Productos& c_p) 
{
    int p_tenian = inventario[id_producto].first;
    
    inventario[id_producto].first = tiene;
    inventario[id_producto].second = necesita; 
   
    int dif_t = tiene - p_tenian;
    peso_total += dif_t * c_p.acceder_p(id_producto).consultar_peso();
    volumen_total +=  dif_t * c_p.acceder_p(id_producto).consultar_vol();
}
    
void Ciudad::quitar_producto(int id_producto, Cjt_Productos& c_p) 
{
    int p_tenian = inventario[id_producto].first;

    inventario.erase(id_producto);
    peso_total -= p_tenian * c_p.acceder_p(id_producto).consultar_peso();
    volumen_total -=  p_tenian * c_p.acceder_p(id_producto).consultar_vol();
    escribir_pes_vol();
}  

void Ciudad::reiniciar_inventario() 
{
    inventario.clear();
    peso_total = volumen_total = 0;
}

//# COMERCIAR #//

void Ciudad::comerciar(Ciudad& ciudad2, Cjt_Productos& c_p) 
{
    map<int,pair<int,int>>::iterator it = inventario.begin(); // inventario ciudad 1 (a la que se le aplica el metodo) ciudad2 parametro
    while (it != inventario.end()) {
        int id_producto = (*it).first;  
        int p_sobran_c1 = (*it).second.first - (*it).second.second;
        int p_sobran_c2 = 0;
        if (ciudad2.existe_prod(id_producto)) p_sobran_c2 = ciudad2.inventario.at(id_producto).first - ciudad2.inventario.at(id_producto).second;
        int p_comerciar;

       // si el prod no esta en ciudad2, el valor será 0, por tanto no entra al if
        if (p_sobran_c1 > 0 and p_sobran_c2 < 0) {
            p_comerciar = min(-1*p_sobran_c2, p_sobran_c1);
          
            ciudad2.inventario[id_producto].first += p_comerciar;
            inventario[id_producto].first -= p_comerciar;

            ciudad2.peso_total += p_comerciar * c_p.acceder_p(id_producto).consultar_peso();
            ciudad2.volumen_total += p_comerciar * c_p.acceder_p(id_producto).consultar_vol();
            peso_total -= p_comerciar * c_p.acceder_p(id_producto).consultar_peso();
            volumen_total -= p_comerciar * c_p.acceder_p(id_producto).consultar_vol();
        }
        else if (p_sobran_c1 < 0 and p_sobran_c2 > 0) {
            p_comerciar = min(-1*p_sobran_c1, p_sobran_c2);

            inventario[id_producto].first += p_comerciar;
            ciudad2.inventario[id_producto].first -= p_comerciar;

            peso_total += p_comerciar * c_p.acceder_p(id_producto).consultar_peso();
            volumen_total += p_comerciar * c_p.acceder_p(id_producto).consultar_vol();
            ciudad2.peso_total -= p_comerciar * c_p.acceder_p(id_producto).consultar_peso();
            ciudad2.volumen_total -= p_comerciar * c_p.acceder_p(id_producto).consultar_vol();
        }
        ++it;
    }   
}

//# Lectura i escriptura #//

void Ciudad::leer_inventario(Cjt_Productos& c_p) 
{
    int id_producto;
    pair<int, int> datos; // p_tienen, p_necesitan

    cin >> id_producto >> datos.first >> datos.second;
    inventario[id_producto] = datos;
    peso_total += datos.first * c_p.acceder_p(id_producto).consultar_peso();
    volumen_total += datos.first * c_p.acceder_p(id_producto).consultar_vol();
}

void Ciudad::escribir_pes_vol() const 
{
    cout << peso_total << ' ' << volumen_total << endl; 
}

void Ciudad::escribir_ciudad() 
{
    map<int,pair<int,int>>::iterator it = inventario.begin();
    while (it != inventario.end()) {
        cout << (*it).first << ' ' << (*it).second.first << ' ' << (*it).second.second << endl;
        ++it;
    }
    escribir_pes_vol();
} 