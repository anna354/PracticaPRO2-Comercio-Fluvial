/**
 * @file Rio.cc
 * @brief Implementación de la clase Rio.
 */

#include "Rio.hh"

const string prodNoExists = "error: no existe el producto";
const string cityNoExists = "error: no existe la ciudad";
const string prodInCity = "error: la ciudad ya tiene el producto";
const string prodNoInCity = "error: la ciudad no tiene el producto";
const string SameCity = "error: ciudad repetida";


//# Constructores #//

Rio::Rio() 
{
    rio = BinTree<string> ();
    ciudades = map<string,Ciudad> ();
}

void Rio::crear_rio(BinTree<string>& t, map<string,Ciudad>& c) 
{
    string id_ciudad;
    cin >> id_ciudad;
    if (id_ciudad != "#") {
        c[id_ciudad] = Ciudad();
        BinTree<string> t_izq;
        BinTree<string> t_der;
        crear_rio(t_izq, c);
        crear_rio(t_der, c);
        t = BinTree<string>(id_ciudad, t_izq, t_der);
    }
}
 
//# Consultores #//

bool Rio::existeProducto(int id, Cjt_Productos& c_p) const 
{
    return c_p.existe(id);
}

bool Rio::existeCiudad(string id_ciudad) const 
{  
    return ciudades.count(id_ciudad);   
}

bool Rio::existeProdEnCiudad(string id_ciudad, int id_prod) const 
{
    return ciudades.at(id_ciudad).existe_prod(id_prod); 
}

void Rio::imprimirError(string mensaje_error) const 
{ 
    cout << mensaje_error << endl;
} 

//# Modificadores #//

void Rio::poner_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p) 
{
    int tiene, necesita;
    cin >> tiene >> necesita;
    if (not existeProducto(id_producto, c_p)) imprimirError(prodNoExists);
    else if (not existeCiudad(id_ciudad)) imprimirError(cityNoExists);
    else if (existeProdEnCiudad(id_ciudad, id_producto)) imprimirError(prodInCity);
    else ciudades[id_ciudad].poner_producto(id_producto, tiene, necesita, c_p);
}

void Rio::modificar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p) 
{
    int tienen, necesitan;
    cin >> tienen >> necesitan ;
    if (not existeProducto(id_producto, c_p)) imprimirError(prodNoExists);
    else if (not existeCiudad(id_ciudad)) imprimirError(cityNoExists);
    else if (not existeProdEnCiudad(id_ciudad, id_producto)) imprimirError(prodNoInCity);
    else {
        ciudades[id_ciudad].modificar_producto(id_producto, tienen, necesitan, c_p);
        ciudades[id_ciudad].escribir_pes_vol();
    }
}

void Rio::quitar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p) 
{
    if (not existeProducto(id_producto, c_p)) imprimirError(prodNoExists);
    else if (not existeCiudad(id_ciudad)) imprimirError(cityNoExists);
    else if (not existeProdEnCiudad(id_ciudad, id_producto)) imprimirError(prodNoInCity);
    else ciudades[id_ciudad].quitar_producto(id_producto, c_p);
}

void Rio::consultar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p) {
    if (not existeProducto(id_producto, c_p)) imprimirError(prodNoExists);
    else if (not existeCiudad(id_ciudad)) imprimirError(cityNoExists);
    else if (not existeProdEnCiudad(id_ciudad, id_producto)) imprimirError(prodNoInCity);
    else {
        cout << ciudades[id_ciudad].consultar_p_tienen(id_producto) << ' ';
        cout << ciudades[id_ciudad].consultar_p_necesitan(id_producto) << endl;
    }
}

//# COMERCIAR #//

void Rio::comerciar(string ciudad1, string ciudad2, Cjt_Productos& c_p) 
{
    if (not existeCiudad(ciudad1) or not existeCiudad(ciudad2)) imprimirError(cityNoExists);
    else if (ciudad1 == ciudad2) imprimirError(SameCity);
    else ciudades[ciudad1].comerciar(ciudades[ciudad2], c_p);
}

//# REDISTRIBUIR #//

void Rio::redistribuir(Cjt_Productos& c_p) 
{
    apl_redistribuir(rio, ciudades, c_p);
}

void Rio::apl_redistribuir(BinTree<string>& t, map<string,Ciudad>& ciudades, Cjt_Productos& c_p) 
{
    if (t.empty() or (t.left().empty() and t.right().empty())) return;
    ciudades[t.value()].comerciar(ciudades[t.left().value()], c_p);
    ciudades[t.value()].comerciar(ciudades[t.right().value()], c_p);
    BinTree<string> left = t.left();
    BinTree<string> right = t.right();
    apl_redistribuir(left, ciudades, c_p);
    apl_redistribuir(right, ciudades, c_p);
}

//# HACER VIAJE #//

list<string> Rio::comparardor_rutas(list<string>& l_izq, list<string>& l_der, pair<int,int>& p_c_izq, pair<int,int>& p_v_izq, pair<int,int>& p_c_der, pair<int,int>& p_v_der, string& ciudad, bool comerciado) 
{
    // Ruta mas provechosa con más prod_comerciados, más corto o "derecha".
    if (p_c_izq.second + p_v_izq.second < p_c_der.second + p_v_der.second) {
        l_izq.push_front(ciudad);
        return l_izq;
    }
    else if (p_c_izq.second + p_v_izq.second > p_c_der.second + p_v_der.second) {
        p_c_izq.second = p_c_der.second;
        p_v_izq.second = p_v_der.second;
        l_der.push_front(ciudad);
        return l_der;
    }
    else {
        if (l_izq.empty() and l_der.empty()) {
            if (comerciado) l_izq.push_front(ciudad);
            return l_izq;
        }
        else if (l_der.size() < l_izq.size()) {
            p_c_izq.second = p_c_der.second;
            p_v_izq.second = p_v_der.second;
            l_der.push_front(ciudad);
            return l_der;
        }
        l_izq.push_front(ciudad);
        return l_izq;
    }
} 

list<string> Rio::buscar_ruta(BinTree<string>& t, map<string, Ciudad>& ciudades, pair<int,int>& p_comprar, pair<int,int>& p_vender) 
{ 
    if (t.empty()) return list<string>();

    BinTree<string> t_izq = t.left();
    BinTree<string> t_der = t.right();
    list<string> l_izq, l_der;

    int id = p_comprar.first; 
    bool b_comprar = p_comprar.second > 0;
    bool compra = false;
    if (b_comprar and ciudades.at(t.value()).existe_prod(id)) {
        pair<int, int> datos_c = make_pair(ciudades.at(t.value()).consultar_p_tienen(id), ciudades.at(t.value()).consultar_p_necesitan(id));
        int sobra_c = datos_c.first - datos_c.second;
        compra = sobra_c > 0;
        if (compra) {
            int cantidad_comprada = min(sobra_c, p_comprar.second);
            p_comprar.second -= cantidad_comprada;
        }
    }
    id = p_vender.first;
    bool b_vender = p_vender.second > 0;
    bool vende = false;
    if (b_vender and ciudades.at(t.value()).existe_prod(id)) {
        pair<int, int> datos_v = make_pair(ciudades.at(t.value()).consultar_p_tienen(id), ciudades.at(t.value()).consultar_p_necesitan(id));
        int sobra_v = datos_v.first - datos_v.second;
        vende = sobra_v < 0;
        if (vende) {
            int cantidad_vendida = min(-sobra_v, p_vender.second);
            p_vender.second -= cantidad_vendida;
        }
    }
    // Cada ruta tendra su copia de productos del barco.
    pair<int,int> p_comprar_der = p_comprar;
    pair<int,int> p_vender_der = p_vender;
    if (p_comprar.second > 0 or p_vender.second > 0) {
        l_izq = buscar_ruta(t_izq, ciudades, p_comprar, p_vender);
        l_der = buscar_ruta(t_der, ciudades, p_comprar_der, p_vender_der);
    }
    string ciudad = t.value();
    return comparardor_rutas(l_izq, l_der, p_comprar, p_vender, p_comprar_der, p_vender_der, ciudad, (compra or vende));
}

void Rio::aplicar_ruta(list<string>& ruta, pair<int,int>& p_comprado, pair<int,int>& p_vendido, Cjt_Productos& c_p, int& p_comerciado, string& ultimo_comercio) 
{
    int id_c = p_comprado.first, id_v = p_vendido.first;
    
    list<string>::iterator it = ruta.begin();
    while (it != ruta.end()) {
        if (ciudades.at(*it).existe_prod(id_c)) { 
            pair<int, int> datos_c = make_pair(ciudades[*it].consultar_p_tienen(id_c), ciudades[*it].consultar_p_necesitan(id_c));
            int sobra_c = datos_c.first - datos_c.second;
            if (sobra_c > 0 and p_comprado.second > 0) {
                int cantidad_comprada = min(sobra_c, p_comprado.second);
                p_comerciado += cantidad_comprada;
                p_comprado.second -= cantidad_comprada;
                ciudades[*it].modificar_producto(id_c, (datos_c.first-cantidad_comprada), datos_c.second, c_p);
                ultimo_comercio = *it; // Recordamos cual es la última ciudad con la que hemos hecho algún comercio
            }
        }
        if (ciudades.at(*it).existe_prod(id_v)) {
            pair<int, int> datos_v = make_pair(ciudades[*it].consultar_p_tienen(id_v), ciudades[*it].consultar_p_necesitan(id_v));
            int sobra_v = datos_v.first - datos_v.second;
            if (sobra_v < 0 and p_vendido.second > 0) {
                int cantidad_vendida = min(-sobra_v, p_vendido.second);
                p_comerciado += cantidad_vendida;
                p_vendido.second -= cantidad_vendida;
                ciudades[*it].modificar_producto(id_v, (datos_v.first+cantidad_vendida), datos_v.second, c_p);
                ultimo_comercio = *it; // Recordamos cual es la última ciudad con la que hemos hecho algún comercio
            }
        }
        ++it; 
    }
}
    
void Rio::hacer_viaje(Barco& barco, Cjt_Productos& c_p) 
{
    pair<int,int> productos_c_m = barco.consultar_comprar();
    pair<int,int> productos_v_m = barco.consultar_vender();
   
    pair<int,int> productos_c_i = barco.consultar_comprar();
    pair<int,int> productos_v_i = barco.consultar_vender();
    string ultimo_comercio = "";
    list<string> ruta = buscar_ruta(rio, ciudades, productos_c_m, productos_v_m);
    
    int cantidad_comerciada = 0;
    aplicar_ruta(ruta, productos_c_i, productos_v_i, c_p, cantidad_comerciada, ultimo_comercio);

    if (ultimo_comercio != "") barco.agregar_viaje(ultimo_comercio);
    
    cout << cantidad_comerciada << endl;
}

//# Lectura i escritura #//

void Rio::leer_rio() 
{
    ciudades.clear();
    crear_rio(rio, ciudades);
}

void Rio::leer_inventario(string id_ciudad, Cjt_Productos& c_p) 
{ 
    int cantidad_p;
    if (not existeCiudad(id_ciudad)) { // pese a no existir la ciudad, se consumen los datos.
        imprimirError(cityNoExists);
        string s;
        cin >> cantidad_p; 
        for (int i = 0; i < cantidad_p; ++i) getline(cin,s);
    } else {
        ciudades[id_ciudad].reiniciar_inventario();
        cin >> cantidad_p;
        for (int i = 0; i < cantidad_p; ++i) ciudades[id_ciudad].leer_inventario(c_p); 
    } 
}

void Rio::escribir_ciudad(string id_ciudad) 
{
    if (not existeCiudad(id_ciudad)) imprimirError(cityNoExists);
    else ciudades[id_ciudad].escribir_ciudad();
}