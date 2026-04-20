/** @file Rio.hh
    @brief Especificación de la clase Rio
*/

#ifndef _RIO_HH
#define _RIO_HH

#ifndef NO_DIAGRAM
#include <list>
#include <map>
#include "BinTree.hh"
#endif

#include "Ciudad.hh"
#include "Barco.hh"
using namespace std;


/** @class Rio
    @brief Representa un rio con ciudades situadas en sus afluentes, que a su vez son una gran
    arteria comercial entre las mismas.

    La clase tiene el propósito de añadir, modificar y quitar productos de las ciudades, consultar datos de productos en las ciudades, 
    comerciar, a utilizar la disposición de este para redistribuir y hacer viajes. Además tenemos operaciones de lectura (tanto del rio como 
    de los inventarios de la ciudades) y escritura.
*/
class Rio {

private:
    BinTree<string> rio; //!< Árbol binario de strings que almacena los identificadores de las ciudades.
    /** @brief Map que almacena las ciudades que pertenecen en los afluentes del rio. Tiene como llave el identificador de las 
        ciudades almacenadas en el rio. 
		(Como detalle, se usa un map para hacer más eficiente la búsqueda de una ciudad en el rio dado su 
	    identificador, y no hacer una búsqueda en el BinTree).
		*/
    map<string,Ciudad> ciudades;
    
    /** @brief Consultora de existencia de un producto en el conjunto de productos <em>c_p</em>.
     *  @param id El identificador del producto.
     *  @param c_p Un conjunto de productos.
            \pre <em>Cierto</em>
            \post En caso de que no exista el producto con el identificador <em>id</em> en el 
            conjunto, se devuelve false. En caso contrario, el producto sí existe y se devuelve true.
    */
    bool existeProducto(int id, Cjt_Productos& c_p) const;

    /** @brief Consultora de existencia de una ciudad en el rio.
     *  @param id El identificador de la ciudad.
            \pre <em>Cierto</em>
            \post En caso de que no exista la ciudad con el identificador <em>id</em> en el 
            rio, se devuelve false. En caso contrario, la ciuadad sí existe y se devuelve true.
    */
    bool existeCiudad(string id) const; 

    /** @brief Consultora de existencia de un producto <em>id_producto</em> en una ciudad <em>id_ciudad</em>.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param id_prod El identificador del producto.
            \pre <em>Cierto</em>
            \post En caso de que no exista el producto en el inventario de la ciudad <em>id_ciudad</em>, se
            devuelve false. En caso contrario, el producto sí existe en la ciudad y se devuelve true.
    */
    bool existeProdEnCiudad(string id_ciudad, int id_prod) const;

    /** @brief Escribe por el canal estándar de salida el mensaj de error que corresponda. 
     *  @param mensaje_error El mensaje que se escribirá por pantalla.
            \pre <em>Cierto</em>
            \post  Se imprime el <em>mensaje_error</em> que se indica como parámetro en el canal estándar de 
            salida.
    */
    void imprimirError(string mensaje_error) const;

    /** @brief Función que se encarga de leer los identificadores de las ciudades y almacenar esta 
	    información en un árbol binario de strings. 
     *  @param t Es un árbol binario de strings.
     *  @param c Es un map que asocia un string (id) a una ciudad.
			\pre Estan disponibles en el canal etándar de entrada los identificadores de ciudades en preorden.
			\post El árbol binario <em>t</em> ha sido modificado de forma que en todos los nodos hay
			la información del identificador de la ciudad pertinente. A la par que se añaden las ciudades en el p.i 'rio', 
            también se añaden en el p.i 'ciudades'.
	*/
    void crear_rio(BinTree<string>& t, map<string,Ciudad>& c);

    /** @brief Función que se encarga de buscar una ruta por la izquierda y otra por la derecha de forma recursiva, modificando los productos del
     * barco a su paso.
     *  @param t Es un árbol binario de strings.
     *  @param ciudades Es un map que asocia un string (id) a una ciudad.
     *  @param p_comprar Es un pair de productos a comprar del barco (id, cantidad).
     *  @param p_vender Es un pair de productos a vender del barco (id, cantidad).
			\pre <em>Cierto</em>
			\post Se devuelve la ruta más óptima según la que más maximice el número de productos comerciados, si son igual de provechosas, la más corta o si tienen 
            la misma longitud, la más a la derecha mirando rio arriba.
	*/
    list<string> buscar_ruta(BinTree<string>& t, map<string, Ciudad>& ciudades, pair<int,int>& p_comprar, pair<int,int>& p_vender); 

    /** @brief Función que se encarga de comparar la ruta de la izquierda con la ruta de la derecha y devolver la mejor. 
     *  @param l_izq Una lista de strings para la ruta de la izquierda.
     *  @param l_der Una lista de strings para la ruta de la derecha.
     *  @param p_c_izq Es un pair de productos a comprar del barco (id, cantidad) de la ruta izquierda.
     *  @param p_v_izq Es un pair de productos a vender del barco (id, cantidad) de la ruta izquierda.
     *  @param p_c_der Es un pair de productos a comprar del barco (id, cantidad) de la ruta derecha.
     *  @param p_v_der Es un pair de productos a vender del barco (id, cantidad) de la ruta derecha.
     *  @param ciudad La Ciudad con la que comerciar.
     *  @param compra Es un boolenao para saber si se comercia.
			\pre <em>Cierto</em>
			\post Se devuelve la lista de la izquierda o la derecha escogiendo  la ruta más óptima según la que más maximice el número de productos comerciados, si son igual de provechosas,
            la más corta o si tienen la misma longitud, la más a la derecha mirando rio arriba.
	*/
    list<string> comparardor_rutas(list<string>& l_izq, list<string>& l_der, pair<int,int>& p_c_izq, pair<int,int>& p_v_izq, pair<int,int>& p_c_der, pair<int,int>& p_v_der, string& ciudad, bool compra);  
    
    /** @brief Función que se encarga de aplicar la ruta escogida modificando las ciudades y sus inventarios, y el barco a su paso.
     *  @param ruta Una lista de strings para la ruta escogida con la más óptima.
     *  @param p_comprado Es un pair de productos a comprar del barco (id, cantidad).
     *  @param p_vendido Es un pair de productos a vender del barco (id, cantidad) de la ruta derecha.
     *  @param c_p Un conjunto de productos.
     *  @param p_comerciado Entero que suma los valores que el barco va comerciando.
     *  @param ultimo_comercio Nombre de la ciudad con la que se ha realizado el último comercio.
			\pre <em>Cierto</em>
			\post El barco comercia con todas las ciudades de la ruta, si se puede comprar y vender se modifica el inventario de la ciudad en cuestión. Además llevamos la cuenta de 
            el total de productos comprados y vendidos.
    */
    void aplicar_ruta(list<string>& ruta, pair<int,int>& p_comprado, pair<int,int>& p_vendido, Cjt_Productos& c_p, int& p_comerciado, string& ultimo_comercio);

    /** @brief Función que redistribuye el rio comerciando con todas las ciudades, desde la ciudad de la desembocadura hasta las ciudades de los 
        nacimientos.
     *  @param t Es un árbol binario de strings.
     *  @param ciudades Es un map que asocia un string (id) a una ciudad.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>
			\post Se actualizarán los inventarios de las ciudades que componen el rio tras comerciar las unas con las otras en orden siguiente:
            la ciudad de la desembocadura comercia con su ciudad río arriba a mano derecha y luego con la ciudad río arriba a mano izquierda,
            y así sucesivamente. El <em>c_p</em> es necesario para tener acceso a los valores de los productos.		
	*/
    void apl_redistribuir(BinTree<string>& t, map<string,Ciudad>& ciudades, Cjt_Productos& c_p);

public:

    //# Constructores #//

    /** @brief Constructora por defecto.
            \pre <em>Cierto</em>
            \post El resultado es una Rio con los atributos que lo forman vacíos.
    */
    Rio();
   
    //# Consultores #//

    /** @brief Consultora de la cantidad que tiene y necesita la ciudad de un producto.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param id_producto El identificador del producto a consultar.
     *  @param c_p Un conjunto de productos.
            \pre <em>Cierto</em>, <em>id_ciudad</em> y <em>id_producto</em> pueden ser identidicadores que existan o no 
            en el rio o el conjunto de productos respectivamente.
            \post Se imprime en el canal estándar de salida la cantidad que tiene y necesita la ciudad <em>id_ciudad</em> del producto 
            <em>id_producto</em>. 
    */
    void consultar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p);

    //# Modificadores #//

    /** @brief Modificadora encargada de añadir un productos nuevo a la ciudad.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param id_producto El identificador del producto a añadir.
     *  @param c_p Un conjunto de productos.
            \pre <em>Cierto</em>, <em>id_ciudad</em> y <em>id_producto</em> pueden ser identidicadores que existan o no 
            en el rio o el conjunto de productos respectivamente.
            \post Se comprueba que el producto y la ciudad existan, y que el producto no esté en la ciudad, si todo es
            correcto se añade el producto con el identificador <em>id_producto</em> de la ciudad <em>id_ciudad</em>.
            El <em>c_p</em> es necesario para saber si el producto existe.		
    */
    void poner_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p);
    
    /** @brief Modificadora encargada de cambiar la cantidad que la ciudad tiene y necesita de un producto.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param id_producto El identificador del producto a modificar.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>, <em>id_ciudad</em> y <em>id_producto</em> pueden ser identidicadores que existan o no 
            en el rio o el conjunto de productos respectivamente.
			\post Se comprueba que el producto y la ciudad existan, y que el producto ya esté en la ciudad, si todo es
            correcto se modifica el producto con el identificador <em>id_producto</em> de la ciudad <em>id_ciudad</em>.
            El <em>c_p</em> es necesario para saber si el producto existe.
    */
    void modificar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p);

    /** @brief Modificadora encargada de eliminar un producto de la ciudad.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param id_producto El identificador del producto a eliminar.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>, <em>id_ciudad</em> y <em>id_producto</em> pueden ser identidicadores que existan o no 
            en el rio o el conjunto de productos respectivamente.
			\post Se comprueba que el producto y la ciudad existan, y que el producto ya esté en la ciudad, si todo es
            correcto se elimina el producto con el identificador <em>id_producto</em> de la ciudad <em>id_ciudad</em>. 
            El <em>c_p</em> es necesario para saber si el producto existe.		
	*/
    void quitar_producto(string id_ciudad, int id_producto, Cjt_Productos& c_p);

    //# COMERCIAR #//

    /** @brief Función que comercia entre dos ciudades diferentes.
     *  @param ciudad1 Una ciudad para comerciar.
     *  @param ciudad2 Otra ciudad para comerciar.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>, <em>ciudad1</em> y <em>ciudad2</em> pueden ser identidicadores que existan o no 
            en el rio.
			\post Se comprueba que las dos ciudadades existan y que sean diferentes entre ellas, si todo es correcto la ciudad con el identificador <em>ciudad1</em> 
            comercia (una ciudad le da a la otra todos los productos que le sobren hasta alcanzar los que la otra necesite) 
            con la otra ciudad <em>ciudad2</em>. El <em>c_p</em> es necesario para acceder a los valores de los producto que se comerciarán.			
	*/
    void comerciar(string ciudad1, string ciudad2, Cjt_Productos& c_p);

    //# REDISTRIBUIR #//

    /** @brief Función que redistribuye el rio comerciando con todas las ciudades, desde la ciudad de la desembocadura hasta las ciudades de los 
        nacimientos.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>
			\post Se actualizarán los inventarios de las ciudades que componen el rio tras comerciar las unas con las otras en orden siguiente:
            la ciudad de la desembocadura comercia con su ciudad río arriba a mano derecha y luego con la ciudad río arriba a mano izquierda,
            y así sucesivamente. El <em>c_p</em> es necesario para tener acceso a los valores de los productos.		
	*/
    void redistribuir(Cjt_Productos& c_p);

    //# HACER VIAJE #//

    /** @brief Función que realiza un viaje en el rio comerciando con el barco y los productos que vende y compra con las ciudades de la ruta más óptima.
     *  Aquella que maximice el número de productos comerciados, la más corta o la más a la derecha mirando rio arriba.
     *  @param barco El Barco que realizará el viaje.
     *  @param c_p Un conjunto de productos.
	 		\pre <em>Cierto</em>
			\post Se buscará la mejor ruta posible según unos criterios, y se aplicará la ruta donde se comerciará todo lo que se pueda con las 
            cantidades a comprar y vender del <em>barco</em> con los que tiene y necesita cada ciudad. Al final se escribirá el total de los productos comerciados 
            (comprados y vendidos por el barco) por el canal estándar de salida. El <em>c_p</em> es necesario para tener acceso a los valores de los productos.		
	*/
    void hacer_viaje(Barco& barco, Cjt_Productos& c_p);

    //# Lectura i escriptura #//

    /** @brief Lectura del rio y las ciudades que lo forman. 
			\pre Está disponible en el canal standard de entrada la información de los 
			las ciudades, en forma de árbol binario de strings.
			\post El árbol binario de strings que almacena la información de las ciudades
			ha sido actualizado en base a los datos leídos.
		*/
    void leer_rio();

    /** @brief Lectura del inventario de una ciudad.
     *  @param id_ciudad El identificador de la ciudad.
     *  @param c_p Un conjunto de productos.
		 	\pre Esta disponible en el canal etándar de entrada la información de la cantidad de productos a añadir. El <em>id_ciudad</em> 
            puede ser un identidicador que exista o no en el rio.
			\post Se comprueba que la ciudad exista, en caso de que no exista se consumiran los datos igualmente per sin usarse, por otro lado, 
            si todo es correcto se leerá el inventario de la ciudad con el identificador <em>id_ciudad</em>. Se leerá la cantidad de productos que 
            se añadirán y se leerán uno a uno. El <em>c_p</em> es necesario para tener acceso al peso y volumen de los productos.		
	*/
    void leer_inventario(string id_ciudad, Cjt_Productos& c_p); // le paso por ref const (para que no se modifique) el catalogo de productos disponible
   
    /** @brief Método que se encarga de escribir el inventario de la ciudad en el canal estándar de salida.
     *  @param id_ciudad El identificador de la ciudad.
		 	\pre <em>Cierto</em>
			\post Se escribe los datos del inventario de la ciudad <em>id_ciudad</em> en el canal etándar de salida. 
	*/
    void escribir_ciudad(string id_ciudad);

};
#endif